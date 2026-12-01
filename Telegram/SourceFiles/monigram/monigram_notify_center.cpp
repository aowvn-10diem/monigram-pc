/*
This file is part of Monigram Desktop,
a fork of Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "monigram/monigram_notify_center.h"

#include "data/data_peer.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/labels.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_settings.h"

#include <QtCore/QDateTime>

namespace Monigram {
namespace {

constexpr auto kMaxEntries = 200;
constexpr auto kShownEntries = 60;

[[nodiscard]] QString Pick(
		const QString &vietnamese,
		const QString &english) {
	return Lang::IsVietnameseUi() ? vietnamese : english;
}

[[nodiscard]] QString KindLabel(NotifyKind kind) {
	switch (kind) {
	case NotifyKind::Reminder: return Pick(u"Nh\u1eafc vi\u1ec7c"_q, u"Reminder"_q);
	case NotifyKind::Activity: return Pick(u"Ho\u1ea1t \u0111\u1ed9ng"_q, u"Activity"_q);
	case NotifyKind::Message: break;
	}
	return Pick(u"Tin nh\u1eafn"_q, u"Message"_q);
}

[[nodiscard]] QString OneLine(QString text) {
	text.replace(QChar('\n'), QChar(' '));
	return text.trimmed();
}

} // namespace

NotifyCenter &NotifyCenter::Instance() {
	static auto instance = NotifyCenter();
	return instance;
}

void NotifyCenter::add(NotifyEntry entry) {
	_entries.push_back(std::move(entry));
	if (int(_entries.size()) > kMaxEntries) {
		_entries.erase(_entries.begin());
	}
	_changes.fire({});
}

void NotifyCenter::markAllRead() {
	auto changed = false;
	for (auto &entry : _entries) {
		if (!entry.read) {
			entry.read = true;
			changed = true;
		}
	}
	if (changed) {
		_changes.fire({});
	}
}

void NotifyCenter::clear() {
	if (!_entries.empty()) {
		_entries.clear();
		_changes.fire({});
	}
}

int NotifyCenter::unreadCount() const {
	auto result = 0;
	for (const auto &entry : _entries) {
		if (!entry.read) {
			++result;
		}
	}
	return result;
}

void RecordNotification(
		not_null<HistoryItem*> item,
		bool reaction,
		bool pollVote) {
	const auto peer = item->history()->peer;
	auto entry = NotifyEntry();
	entry.peerId = peer->id;
	entry.itemId = item->id;
	entry.when = item->date();
	entry.title = peer->name();
	entry.text = OneLine(item->notificationText().text);
	if (reaction || pollVote) {
		entry.kind = NotifyKind::Activity;
		const auto prefix = pollVote
			? Pick(u"\u0110\u00e3 b\u00ecnh ch\u1ecdn"_q, u"Voted"_q)
			: Pick(u"\u0110\u00e3 th\u1ea3 c\u1ea3m x\u00fac"_q, u"Reacted"_q);
		entry.text = entry.text.isEmpty()
			? prefix
			: (prefix + QString::fromUtf8(" \xc2\xb7 ") + entry.text);
	} else if (peer->isSelf() && item->isFromScheduled()) {
		entry.kind = NotifyKind::Reminder;
	}
	NotifyCenter::Instance().add(std::move(entry));
}

rpl::producer<QString> NotifyCenterLabel() {
	return (rpl::single(rpl::empty) | rpl::then(rpl::merge(
		NotifyCenter::Instance().changes(),
		Lang::Updated()
	))) | rpl::map([] {
		auto result = Pick(u"Trung t\u00e2m th\u00f4ng b\u00e1o"_q, u"Notification center"_q);
		if (const auto unread = NotifyCenter::Instance().unreadCount()) {
			result += QString::fromLatin1(" (%1)").arg(unread);
		}
		return result;
	});
}

void ShowNotifyCenterBox(not_null<Window::SessionController*> controller) {
	controller->show(Box([=](not_null<Ui::GenericBox*> box) {
		box->setTitle(rpl::single(Pick(u"Trung t\u00e2m th\u00f4ng b\u00e1o"_q, u"Notification center"_q)));
		box->setWidth(st::boxWideWidth);

		const auto layout = box->verticalLayout();
		const auto &entries = NotifyCenter::Instance().entries();
		if (entries.empty()) {
			layout->add(
				object_ptr<Ui::FlatLabel>(
					box,
					Pick(u"Ch\u01b0a c\u00f3 th\u00f4ng b\u00e1o n\u00e0o."_q, u"No notifications yet."_q),
					st::boxLabel),
				st::boxRowPadding);
		}
		auto shown = 0;
		for (auto i = entries.rbegin(); i != entries.rend(); ++i) {
			if (++shown > kShownEntries) {
				break;
			}
			const auto &entry = *i;
			auto line = (entry.read ? QString() : QString::fromUtf8("\xe2\x97\x8f "))
				+ QDateTime::fromSecsSinceEpoch(entry.when).toString(
					QString::fromLatin1("HH:mm"))
				+ QString::fromLatin1(" [")
				+ KindLabel(entry.kind)
				+ QString::fromLatin1("] ")
				+ entry.title
				+ (entry.text.isEmpty()
					? QString()
					: (QString::fromLatin1(": ") + entry.text));
			const auto row = layout->add(object_ptr<Ui::SettingsButton>(
				box,
				rpl::single(line),
				st::settingsButtonNoIcon));
			const auto peerId = entry.peerId;
			const auto itemId = entry.itemId;
			row->setClickedCallback([=] {
				box->closeBox();
				controller->showPeerHistory(
					peerId,
					Window::SectionShow::Way::Forward,
					itemId);
			});
		}
		NotifyCenter::Instance().markAllRead();

		box->addButton(tr::lng_close(), [=] { box->closeBox(); });
		box->addLeftButton(rpl::single(Pick(u"X\u00f3a h\u1ebft"_q, u"Clear all"_q)), [=] {
			NotifyCenter::Instance().clear();
			box->closeBox();
		});
	}));
}

} // namespace Monigram
