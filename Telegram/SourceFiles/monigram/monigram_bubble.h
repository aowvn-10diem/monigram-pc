/*
This file is part of Monigram Desktop,
a fork of Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

namespace Monigram {

// Floating "chat head" bubble, like the old Messenger for desktop.
// Off by default, switched in Settings > Notifications.
[[nodiscard]] bool BubbleEnabled();
void SetBubbleEnabled(bool enabled);

// Called once at startup, creates the bubble if it is enabled.
void StartBubble();

} // namespace Monigram
