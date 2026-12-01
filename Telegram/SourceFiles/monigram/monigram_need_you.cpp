/*
This file is part of Monigram Desktop,
a fork of Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "monigram/monigram_need_you.h"

#include "data/data_msg_id.h"
#include "data/data_peer.h"
#include "data/data_session.h"
#include "data/data_user.h"
#include "dialogs/dialogs_indexed_list.h"
#include "dialogs/dialogs_main_list.h"
#include "dialogs/dialogs_row.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "ui/painter.h"
#include "window/window_session_controller.h"

#include "styles/style_basic.h"
#include "styles/style_dialogs.h"

#include <QtGui/QMouseEvent>

namespace Monigram {
namespace {

constexpr auto kMaxRows = 3;
constexpr auto kScanLimit = 80;
constexpr auto kHeaderHeight = 26;
constexpr auto kRowHeight = 44;
constexpr auto kPhoto = 32;
constexpr auto kSidePadding = 14;
constexpr auto kBottomPadding = 6;

[[nodiscard]] QString Pick(
		const QString &vietnamese,
		const QString &english) {
	return Lang::IsVietnameseUi() ? vietnamese : english;
}

} // namespace

NeedYouBar::NeedYouBar(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: RpWidget(parent)
, _controller(controller) {
	setMouseTracking(true);
	_refresh.setCallback([=] { refresh(); });

	auto &data = controller->session().data();
	rpl::merge(
		data.unreadBadgeChanges(),
		data.chatsListChanges() | rpl::to_empty
	) | rpl::on_next([=] {
		scheduleRefresh();
	}, lifetime());

	events(
	) | rpl::filter([](not_null<QEvent*> e) {
		return e->type() == QEvent::Leave;
	}) | rpl::on_next([=] {
		if (_over != -1) {
			_over = -1;
			setCursor(style::cur_default);
			update();
		}
	}, lifetime());

	hide();
	refresh();
}

void NeedYouBar::scheduleRefresh() {
	if (!_refresh.isActive()) {
		_refresh.callOnce(250);
	}
}

int NeedYouBar::desiredHeight() const {
	if (_items.empty()) {
		return 0;
	}
	return kHeaderHeight
		+ int(_items.size()) * kRowHeight
		+ kBottomPadding;
}

void NeedYouBar::refresh() {
	auto items = std::vector<Item>();
	auto total = 0;
	auto scanned = 0;
	const auto list = _controller->session().data().chatsList()->indexed();
	for (const auto &row : *list) {
		if (++scanned > kScanLimit) {
			break;
		}
		const auto history = row->history();
		if (!history) {
			continue;
		}
		const auto peer = history->peer;
		if (peer->isSelf() || peer->isBot()) {
			continue;
		}
		const auto state = history->chatListUnreadState();
		const auto mention = (state.mentions > 0);
		const auto waiting = peer->isUser()
			&& (state.messages > 0 || state.marks > 0);
		if (!mention && !waiting) {
			continue;
		}
		++total;
		if (int(items.size()) >= kMaxRows) {
			continue;
		}
		auto text = QString();
		if (const auto last = history->lastMessage()) {
			text = last->notificationText().text;
			text.replace(QChar('\n'), QChar(' '));
		}
		auto item = Item{ .peer = peer };
		item.text = text.trimmed();
		item.unread = std::max(state.messages, mention ? 1 : 0);
		item.mention = mention;
		if (const auto old = ranges::find(
				_items,
				peer.get(),
				[](const Item &i) { return i.peer.get(); });
			old != end(_items)) {
			item.userpic = std::move(old->userpic);
		}
		items.push_back(std::move(item));
	}
	_items = std::move(items);
	_total = total;
	_over = -1;
	resizeToWidth(width());
	update();
}

int NeedYouBar::resizeGetHeight(int newWidth) {
	return desiredHeight();
}

int NeedYouBar::rowAt(QPoint point) const {
	const auto top = kHeaderHeight;
	if (point.y() < top) {
		return -1;
	}
	const auto index = (point.y() - top) / kRowHeight;
	return (index >= 0 && index < int(_items.size())) ? index : -1;
}

void NeedYouBar::paintEvent(QPaintEvent *e) {
	auto p = Painter(this);
	p.fillRect(rect(), st::dialogsBg);
	if (_items.empty()) {
		return;
	}
	auto hq = PainterHighQualityEnabler(p);
	p.setFont(st::semiboldFont);
	p.setPen(st::dialogsNameFg);
	const auto title = Pick(u"Cần bạn"_q, u"Needs you"_q)
		+ u" ("_q + QString::number(_total) + u')';
	p.drawTextLeft(kSidePadding, 5, width(), title);

	for (auto i = 0, count = int(_items.size()); i != count; ++i) {
		auto &item = _items[i];
		const auto top = kHeaderHeight + i * kRowHeight;
		if (i == _over) {
			p.fillRect(0, top, width(), kRowHeight, st::dialogsBgOver);
		}
		item.peer->paintUserpicLeft(
			p,
			item.userpic,
			kSidePadding,
			top + (kRowHeight - kPhoto) / 2,
			width(),
			kPhoto);
		const auto textLeft = kSidePadding + kPhoto + 10;
		const auto badge = 22;
		const auto textWidth = width() - textLeft - kSidePadding - badge - 6;
		p.setFont(st::semiboldFont);
		p.setPen(st::dialogsNameFg);
		p.drawTextLeft(
			textLeft,
			top + 5,
			width(),
			st::semiboldFont->elided(item.peer->name(), textWidth));
		p.setFont(st::normalFont);
		p.setPen(st::dialogsTextFg);
		p.drawTextLeft(
			textLeft,
			top + 23,
			width(),
			st::normalFont->elided(item.text, textWidth));
		const auto label = item.mention
			? QString(QChar('@'))
			: QString::number(std::min(item.unread, 99));
		const auto bx = width() - kSidePadding - badge;
		const auto by = top + (kRowHeight - badge) / 2;
		p.setPen(Qt::NoPen);
		p.setBrush(st::dialogsUnreadBg);
		p.drawEllipse(QRectF(bx, by, badge, badge));
		p.setPen(st::dialogsUnreadFg);
		p.setFont(st::semiboldFont);
		p.drawText(
			QRectF(bx, by, badge, badge),
			Qt::AlignCenter,
			label);
	}
	p.setPen(Qt::NoPen);
	p.fillRect(0, height() - 1, width(), 1, st::shadowFg);
}

void NeedYouBar::mouseMoveEvent(QMouseEvent *e) {
	const auto over = rowAt(e->pos());
	if (_over != over) {
		_over = over;
		setCursor((over >= 0) ? style::cur_pointer : style::cur_default);
		update();
	}
}

void NeedYouBar::mousePressEvent(QMouseEvent *e) {
	if (e->button() != Qt::LeftButton) {
		return;
	}
	const auto index = rowAt(e->pos());
	if (index < 0) {
		return;
	}
	const auto peerId = _items[index].peer->id;
	_controller->showPeerHistory(
		peerId,
		Window::SectionShow::Way::Forward,
		ShowAtUnreadMsgId);
}

} // namespace Monigram
