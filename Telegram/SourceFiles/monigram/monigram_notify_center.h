/*
This file is part of Monigram Desktop,
a fork of Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "data/data_msg_id.h"
#include "data/data_peer_id.h"

#include <rpl/rpl.h>

#include <vector>

class HistoryItem;

namespace Window {
class SessionController;
} // namespace Window

namespace Monigram {

enum class NotifyKind {
	Message,
	Reminder,
	Activity,
};

struct NotifyEntry {
	NotifyKind kind = NotifyKind::Message;
	PeerId peerId;
	MsgId itemId;
	QString title;
	QString text;
	qint64 when = 0;
	bool read = false;
};

// In-memory list of the notifications shown during this run, with an
// unread counter. It feeds the notification center box.
class NotifyCenter final {
public:
	[[nodiscard]] static NotifyCenter &Instance();

	void add(NotifyEntry entry);
	void markAllRead();
	void clear();

	[[nodiscard]] const std::vector<NotifyEntry> &entries() const {
		return _entries;
	}
	[[nodiscard]] int unreadCount() const;
	[[nodiscard]] rpl::producer<> changes() const {
		return _changes.events();
	}

private:
	std::vector<NotifyEntry> _entries;
	rpl::event_stream<> _changes;

};

// Called right before a notification is shown to the user.
void RecordNotification(
	not_null<HistoryItem*> item,
	bool reaction,
	bool pollVote);

// "Notification center (N)", updated with the language and the counter.
[[nodiscard]] rpl::producer<QString> NotifyCenterLabel();

void ShowNotifyCenterBox(not_null<Window::SessionController*> controller);

} // namespace Monigram
