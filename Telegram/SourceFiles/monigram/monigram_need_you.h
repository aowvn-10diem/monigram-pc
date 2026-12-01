/*
This file is part of Monigram Desktop,
a fork of Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "base/timer.h"
#include "ui/rp_widget.h"
#include "ui/userpic_view.h"

class PeerData;

namespace Window {
class SessionController;
} // namespace Window

namespace Monigram {

// "Cần bạn" strip above the chat list: people waiting for a reply
// (unmuted private chats with unread messages) and chats with a mention.
class NeedYouBar final : public Ui::RpWidget {
public:
	NeedYouBar(
		QWidget *parent,
		not_null<Window::SessionController*> controller);

private:
	struct Item {
		not_null<PeerData*> peer;
		QString text;
		int unread = 0;
		bool mention = false;
		Ui::PeerUserpicView userpic;
	};

	int resizeGetHeight(int newWidth) override;
	void paintEvent(QPaintEvent *e) override;
	void mouseMoveEvent(QMouseEvent *e) override;
	void mousePressEvent(QMouseEvent *e) override;
	void leaveEvent(QEvent *e) override;

	void scheduleRefresh();
	void refresh();
	[[nodiscard]] int rowAt(QPoint point) const;
	[[nodiscard]] int desiredHeight() const;

	const not_null<Window::SessionController*> _controller;
	std::vector<Item> _items;
	int _total = 0;
	int _over = -1;
	base::Timer _refresh;

};

} // namespace Monigram
