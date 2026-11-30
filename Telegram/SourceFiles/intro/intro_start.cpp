/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "intro/intro_start.h"

#include "intro/intro_phone.h"
#include "intro/intro_qr.h"
#include "lang/lang_keys.h"
#include "main/main_account.h"
#include "main/main_app_config.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/labels.h"

namespace Intro {
namespace details {

StartWidget::StartWidget(
	QWidget *parent,
	not_null<Main::Account*> account,
	not_null<Data*> data)
: Step(parent, account, data, true) {
	setMouseTracking(true);
	setTitleText(rpl::single(u"Monigram"_q));
	setDescriptionText(rpl::producer<QString>(
		(rpl::single(rpl::empty) | rpl::then(Lang::Updated()))
			| rpl::map([] {
				return Lang::IsVietnameseUi()
					? u"Nh\u1eafn tin cho c\u00f4ng vi\u1ec7c.\nNhanh, nh\u1eb9 v\u00e0 b\u1ea3o m\u1eadt."_q
					: u"Messaging built for work.\nFast, light and secure."_q;
			})));
	show();
}

void StartWidget::submit() {
	account().destroyStaleAuthorizationKeys();
	goNext<QrWidget>();
}

rpl::producer<QString> StartWidget::nextButtonText() const {
	return (rpl::single(rpl::empty) | rpl::then(Lang::Updated()))
		| rpl::map([] {
			return Lang::IsVietnameseUi()
				? u"B\u1eaft \u0111\u1ea7u nh\u1eafn tin"_q
				: tr::lng_start_msgs(tr::now);
		});
}

rpl::producer<> StartWidget::nextButtonFocusRequests() const {
	return _nextButtonFocusRequests.events();
}

void StartWidget::activate() {
	Step::activate();
	setInnerFocus();
}

void StartWidget::setInnerFocus() {
	_nextButtonFocusRequests.fire({});
}

} // namespace details
} // namespace Intro
