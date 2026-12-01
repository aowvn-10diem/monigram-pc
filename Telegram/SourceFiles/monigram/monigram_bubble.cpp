/*
This file is part of Monigram Desktop,
a fork of Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "monigram/monigram_bubble.h"

#include "core/application.h"
#include "settings.h"
#include "monigram/monigram_notify_center.h"
#include "window/window_controller.h"
#include "window/window_session_controller.h"

#include <algorithm>
#include <optional>

#include <QtCore/QFile>
#include <QtCore/QPointer>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QGuiApplication>
#include <QtGui/QMouseEvent>
#include <QtGui/QPainter>
#include <QtGui/QPainterPath>
#include <QtGui/QPixmap>
#include <QtGui/QScreen>
#include <QtWidgets/QWidget>

namespace Monigram {
namespace {

constexpr auto kBubbleSize = 64;
constexpr auto kCircleSize = 56;
constexpr auto kDragThreshold = 5;

[[nodiscard]] QString EnabledMarkerPath() {
	return cWorkingDir() + u"tdata/monigram_bubble_on"_q;
}

[[nodiscard]] QString PositionPath() {
	return cWorkingDir() + u"tdata/monigram_bubble_pos"_q;
}

class BubbleWidget final : public QWidget {
public:
	BubbleWidget();

	void setUnread(int count);
	void previewFor(int milliseconds);
	void refreshVisibility();

protected:
	void paintEvent(QPaintEvent *e) override;
	void mousePressEvent(QMouseEvent *e) override;
	void mouseMoveEvent(QMouseEvent *e) override;
	void mouseReleaseEvent(QMouseEvent *e) override;

private:
	void restorePosition();
	void savePosition() const;
	void ensureOnScreen();
	void openChats();

	QPixmap _logo;
	int _unread = 0;
	bool _pressed = false;
	bool _dragging = false;
	bool _previewing = false;
	QPoint _pressGlobal;
	QPoint _pressTopLeft;

};

BubbleWidget::BubbleWidget()
: QWidget(
	nullptr,
	Qt::Tool
		| Qt::FramelessWindowHint
		| Qt::WindowStaysOnTopHint
		| Qt::WindowDoesNotAcceptFocus
		| Qt::NoDropShadowWindowHint) {
	setAttribute(Qt::WA_TranslucentBackground);
	setAttribute(Qt::WA_ShowWithoutActivating);
	setAttribute(Qt::WA_AlwaysShowToolTips);
	setCursor(Qt::PointingHandCursor);
	setFixedSize(kBubbleSize, kBubbleSize);
	_logo = QPixmap(u":/gui/art/logo_256.png"_q);

	restorePosition();

	QObject::connect(
		qApp,
		&QGuiApplication::applicationStateChanged,
		this,
		[=](Qt::ApplicationState) { refreshVisibility(); });
	QObject::connect(
		qApp,
		&QGuiApplication::screenRemoved,
		this,
		[=](QScreen *) { QTimer::singleShot(0, this, [=] { ensureOnScreen(); }); });
	QObject::connect(
		qApp,
		&QGuiApplication::primaryScreenChanged,
		this,
		[=](QScreen *) { QTimer::singleShot(0, this, [=] { ensureOnScreen(); }); });
}

void BubbleWidget::setUnread(int count) {
	if (_unread == count) {
		return;
	}
	_unread = count;
	update();
}

void BubbleWidget::previewFor(int milliseconds) {
	_previewing = true;
	refreshVisibility();
	QTimer::singleShot(milliseconds, this, [=] {
		_previewing = false;
		refreshVisibility();
	});
}

void BubbleWidget::refreshVisibility() {
	if (_pressed) {
		return;
	}
	const auto active = (QGuiApplication::applicationState()
		== Qt::ApplicationActive);
	const auto shouldShow = _previewing || !active;
	if (shouldShow && !isVisible()) {
		ensureOnScreen();
		show();
		raise();
	} else if (!shouldShow && isVisible()) {
		hide();
	}
}

void BubbleWidget::paintEvent(QPaintEvent *e) {
	auto p = QPainter(this);
	p.setRenderHint(QPainter::Antialiasing);
	p.setRenderHint(QPainter::SmoothPixmapTransform);

	const auto offset = (kBubbleSize - kCircleSize) / 2;
	const auto circle = QRectF(offset, offset, kCircleSize, kCircleSize);

	// Soft shadow.
	p.setPen(Qt::NoPen);
	p.setBrush(QColor(0, 0, 0, 45));
	p.drawEllipse(circle.translated(0, 2));

	auto gradient = QLinearGradient(circle.topLeft(), circle.bottomRight());
	gradient.setColorAt(0., QColor(0x07, 0x58, 0xC8));
	gradient.setColorAt(0.5, QColor(0x07, 0x9C, 0xB3));
	gradient.setColorAt(1., QColor(0x12, 0xBA, 0x7A));
	p.setBrush(gradient);
	p.drawEllipse(circle);

	if (!_logo.isNull()) {
		auto clip = QPainterPath();
		clip.addEllipse(circle.adjusted(3, 3, -3, -3));
		p.save();
		p.setClipPath(clip);
		p.drawPixmap(
			circle.adjusted(3, 3, -3, -3).toRect(),
			_logo);
		p.restore();
	}
	p.setPen(QPen(QColor(255, 255, 255, 230), 2));
	p.setBrush(Qt::NoBrush);
	p.drawEllipse(circle.adjusted(1, 1, -1, -1));

	if (_unread > 0) {
		const auto text = (_unread > 99)
			? u"99+"_q
			: QString::number(_unread);
		auto font = p.font();
		font.setBold(true);
		font.setPixelSize(11);
		p.setFont(font);
		const auto width = std::max(
			20,
			p.fontMetrics().horizontalAdvance(text) + 10);
		const auto badge = QRectF(
			kBubbleSize - width - 1,
			1,
			width,
			20);
		p.setPen(Qt::NoPen);
		p.setBrush(QColor(0xE5, 0x45, 0x3A));
		p.drawRoundedRect(badge, 10, 10);
		p.setPen(QColor(255, 255, 255));
		p.drawText(badge, Qt::AlignCenter, text);
	}
}

void BubbleWidget::mousePressEvent(QMouseEvent *e) {
	if (e->button() != Qt::LeftButton) {
		return;
	}
	_pressed = true;
	_dragging = false;
	_pressGlobal = e->globalPosition().toPoint();
	_pressTopLeft = pos();
}

void BubbleWidget::mouseMoveEvent(QMouseEvent *e) {
	if (!_pressed) {
		return;
	}
	const auto delta = e->globalPosition().toPoint() - _pressGlobal;
	if (!_dragging && delta.manhattanLength() >= kDragThreshold) {
		_dragging = true;
	}
	if (_dragging) {
		move(_pressTopLeft + delta);
	}
}

void BubbleWidget::mouseReleaseEvent(QMouseEvent *e) {
	if (e->button() != Qt::LeftButton || !_pressed) {
		return;
	}
	const auto wasDragging = _dragging;
	_pressed = false;
	_dragging = false;
	if (wasDragging) {
		ensureOnScreen();
		savePosition();
	} else {
		openChats();
	}
	refreshVisibility();
}

void BubbleWidget::restorePosition() {
	auto position = std::optional<QPoint>();
	auto screenName = QString();
	if (auto file = QFile(PositionPath()); file.open(QIODevice::ReadOnly)) {
		auto stream = QTextStream(&file);
		auto x = 0;
		auto y = 0;
		stream >> x >> y;
		screenName = stream.readLine().trimmed();
		if (stream.status() == QTextStream::Ok) {
			position = QPoint(x, y);
		}
	}
	if (position) {
		move(*position);
		const auto screens = QGuiApplication::screens();
		const auto known = screenName.isEmpty()
			|| std::any_of(screens.begin(), screens.end(), [&](QScreen *s) {
				return s->name() == screenName;
			});
		if (!known) {
			position = std::nullopt;
		}
	}
	if (!position) {
		const auto screen = QGuiApplication::primaryScreen();
		const auto area = screen
			? screen->availableGeometry()
			: QRect(0, 0, 1280, 720);
		move(area.right() - kBubbleSize - 24, area.bottom() - kBubbleSize - 120);
	}
	ensureOnScreen();
}

void BubbleWidget::savePosition() const {
	auto file = QFile(PositionPath());
	if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		return;
	}
	auto stream = QTextStream(&file);
	const auto screen = QGuiApplication::screenAt(geometry().center());
	stream << x() << ' ' << y() << ' ' << (screen ? screen->name() : QString());
}

void BubbleWidget::ensureOnScreen() {
	// Keep the bubble fully inside the screen it is on, or the primary
	// screen if its screen is gone (multi-monitor, changed DPI or layout).
	auto screen = QGuiApplication::screenAt(geometry().center());
	if (!screen) {
		screen = QGuiApplication::primaryScreen();
	}
	if (!screen) {
		return;
	}
	const auto area = screen->availableGeometry();
	const auto left = std::clamp(
		x(),
		area.left(),
		std::max(area.left(), area.right() - kBubbleSize + 1));
	const auto top = std::clamp(
		y(),
		area.top(),
		std::max(area.top(), area.bottom() - kBubbleSize + 1));
	if (left != x() || top != y()) {
		move(left, top);
	}
}

void BubbleWidget::openChats() {
	const auto window = Core::App().activePrimaryWindow();
	if (!window) {
		return;
	}
	window->activate();
	if (const auto controller = window->sessionController()) {
		ShowNotifyCenterBox(controller);
	}
}

std::unique_ptr<BubbleWidget> GlobalBubble;
rpl::lifetime GlobalLifetime;
bool GlobalQuitHooked = false;

void CreateBubble() {
	if (GlobalBubble) {
		return;
	}
	GlobalBubble = std::make_unique<BubbleWidget>();
	GlobalBubble->setUnread(Core::App().unreadBadge());
	Core::App().unreadBadgeChanges(
	) | rpl::on_next([] {
		if (GlobalBubble) {
			GlobalBubble->setUnread(Core::App().unreadBadge());
		}
	}, GlobalLifetime);
	if (!GlobalQuitHooked) {
		GlobalQuitHooked = true;
		QObject::connect(qApp, &QCoreApplication::aboutToQuit, [] {
			GlobalLifetime.destroy();
			GlobalBubble = nullptr;
		});
	}
}

void DestroyBubble() {
	GlobalLifetime.destroy();
	GlobalBubble = nullptr;
}

} // namespace

bool BubbleEnabled() {
	return QFile::exists(EnabledMarkerPath());
}

void SetBubbleEnabled(bool enabled) {
	if (enabled) {
		auto file = QFile(EnabledMarkerPath());
		if (file.open(QIODevice::WriteOnly)) {
			file.close();
		}
		CreateBubble();
		GlobalBubble->previewFor(4000);
	} else {
		QFile::remove(EnabledMarkerPath());
		DestroyBubble();
	}
}

void StartBubble() {
	if (!BubbleEnabled()) {
		return;
	}
	CreateBubble();
	GlobalBubble->refreshVisibility();
}

} // namespace Monigram
