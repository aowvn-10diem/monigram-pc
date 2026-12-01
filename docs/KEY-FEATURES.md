# Monigram: Tính năng key (chuẩn chung mọi nền tảng)

Phiên bản tài liệu: v1.3, ngày 01/12/2026. Chủ sở hữu: Bình Minh (AowVN).
Áp dụng cho: Android (`aowvn-10diem/Monigram`), PC (`aowvn-10diem/monigram-pc`), Web và iOS khi có.

**Luật chung:** mọi bản cập nhật của bất kỳ nền tảng nào (tính năng mới, gộp bản Telegram mới, sửa lỗi lớn) **phải giữ nguyên các tính năng key dưới đây**. Trước khi merge: (1) đọc cột "Quy tắc không được phá" của mọi key mà bản cập nhật chạm tới, (2) chạy các tiêu chí chấp nhận liên quan, (3) cập nhật cột trạng thái trong file này cùng PR. Muốn sửa hoặc bỏ một key thì phải có sếp duyệt, ghi vào mục "Nhật ký thay đổi" cuối file.

Chú thích trạng thái: ✅ đã làm và sếp đã xác nhận · 🟡 code xong trong nhánh, chưa test máy thật hoặc chờ build · ⬜ chưa làm · ➖ chưa có kế hoạch / không có trong nguồn.

Nguồn: PLAN.md (do sếp viết), project memory, các thread của dự án (29/11 đến 01/12/2026), `monika/SPIKE.md`, `monika/HOOKS.md`, và hai file tóm tắt bàn giao (`TOM-TAT.md` của PC, `android-ui-handoff.md` của Android). Chỗ nguồn không nói rõ thì ghi **"cần sếp xác nhận"**, không đoán.

---

## 1. Bảng tổng quan

| ID | Tính năng key | Android | PC | Web | iOS |
|---|---|---|---|---|---|
| K1 | Tên hiển thị Monigram + ghi công Telegram/GPL | 🟡 | 🟡 | ➖ | ➖ |
| K2 | Tiếng Việt mặc định, nút đổi English, tự English ở nước ngoài | 🟡 | 🟡 | ➖ | ➖ |
| K3 | Bong bóng chat, mặc định TẮT, bật trong Cài đặt | 🟡 | 🟡 | ➖ | ➖ |
| K4 | Trung tâm thông báo dạng chuông | 🟡 | 🟡 | ➖ | ➖ |
| K5 | Giao diện Ocean + dark mode | 🟡 | 🟡 | ➖ | ➖ |
| K6 | Bố cục: thanh dưới đáy, thẻ "Cần bạn" + tiến độ, avatar góc phải, header gọn (bỏ ba chấm, tìm kiếm) | 🟡 (còn sửa theo chốt 01/12) | ⬜ | ➖ | ➖ |
| K7 | Hiệu năng: mở app nhanh hơn bản gốc, ít animation nhưng mượt | 🟡 | ⬜ | ➖ | ➖ |
| K8 | Thông báo bền hơn bản gốc | 🟡 | ⬜ | ➖ | ➖ |
| K9 | Icon, splash, màn chào Monigram | 🟡 | 🟡 | ➖ | ➖ |
| K10 | Đồng bộ Android và PC | (chuẩn) | (chuẩn) | ➖ | ➖ |
| K11 | Gói Free / Công việc+ (trả phí) | ⬜ | ➖ | ➖ | ➖ |
| K12 | Tuân thủ Telegram API và nguồn mở GPL-2.0 | 🟡 | 🟡 | ➖ | ➖ |
| K13 | Kiến trúc fork: diff tối thiểu, hook có marker, đồng bộ upstream | ✅ | 🟡 | ➖ | ➖ |

Ghi chú nền tảng: iOS "làm sau" (project memory), chưa có repo hay kế hoạch. Web: nguồn không nhắc, ghi ➖. PLAN.md ban đầu ghi "chỉ làm Android"; yêu cầu mới của sếp (29/11) mở thêm PC, nên PLAN.md đã lỗi thời ở điểm này.

---

## 2. Chi tiết từng key

### K1. Tên hiển thị Monigram + ghi công Telegram/GPL
| Mục | Nội dung |
|---|---|
| Mô tả | Mọi chữ "Telegram" **hiển thị cho người dùng** thành "Monigram" (tên app, thư mục media, nhãn danh bạ, tên phiên, tiêu đề theme...). Giữ nguyên: link `t.me`, `telegram.org`, ghi công Telegram/GPL, và các chuỗi nói về dịch vụ Telegram thật (Premium, Support, mã gửi qua app Telegram...). |
| Nguồn | Sếp yêu cầu 29/11 (đổi tên Monigram), 01/12 (đổi mọi chữ hiển thị, giữ t.me/telegram.org/ghi công). |
| Android | 🟡 `strings.xml` AppName + 27 chuỗi, thư mục Tải về/Ảnh/Phim, `SessionsActivity`... đã hook (xem `monika/HOOKS.md`); lượt "đổi mọi chữ" mới code xong, chờ build. `applicationId` `vn.aowvn.monikagram` (debug thêm `.beta`). |
| PC | 🟡 AppName/AppFile "Monigram", AppId mới, dữ liệu ở `%APPDATA%\Monigram`; lượt "đổi mọi chữ" chờ build. |
| Tiêu chí chấp nhận | (1) Duyệt toàn bộ màn chính, Cài đặt, Giới thiệu, thông báo, đăng nhập: không còn chữ "Telegram" nào trỏ về chính app. (2) Link `t.me`, `telegram.org` mở được. (3) Mục Giới thiệu/Giấy phép còn dòng ghi công Telegram và GPL-2.0. (4) Cài song song được với Telegram chính thức (Android). |
| Quy tắc không được phá | Không đổi Java package `org.telegram.*` (PLAN [A3]). Không xóa ghi công/giấy phép. Không dùng logo máy bay giấy trắng nền tròn xanh. Gộp bản Telegram mới xong phải quét lại chữ "Telegram" mới xuất hiện. |
| Dòng ở mục Giới thiệu (sếp chốt 01/12) | **"Ứng dụng không chính thức, phát triển bởi AowVN, sử dụng Telegram API"** (bản tiếng Anh dịch tương ứng, cùng nội dung). Phải có trong mục Giới thiệu, mô tả store và README (README Telegram yêu cầu nói rõ là không chính thức). Không thêm cam kết bảo mật nào khác khi chưa có tính năng đỡ. |

### K2. Ngôn ngữ: tiếng Việt mặc định, đổi nhanh sang English
| Mục | Nội dung |
|---|---|
| Mô tả | Mặc định tiếng Việt. Có nút đổi nhanh VI/EN. Ở quốc gia khác Việt Nam thì tự chuyển English; người dùng đổi lại nhanh được. |
| Nguồn | Sếp 29/11 17:12; 30/11 và 01/12 (nhúng gói Việt, nút góc phải). |
| Android | 🟡 Gói Việt nhúng sẵn `assets/monika_vi.xml` (~10,6 nghìn chuỗi, sinh bằng `scripts/fetch-vi-langpack.py`), `MonikaLocale` chọn Việt/Anh theo quốc gia, nút `MonikaLangChip` ở màn chào + bước nhập số. Chưa có kết quả test máy thật. |
| PC | 🟡 Nhúng `monigram_vi.strings`, mặc định Việt khi chưa chọn, nút ngôn ngữ chuyển cục bộ (màn chào). Chưa build v4. |
| Tiêu chí chấp nhận | (1) Máy cài mới, vùng Việt Nam: mở lên là tiếng Việt, **không cần mạng**. (2) Máy vùng khác: tự English. (3) Nút VI/EN đổi ngay không cần khởi động lại, nhớ lựa chọn. (4) Chuỗi Monigram mới (`Monika*`) có đủ bản Việt và Anh. |
| Quy tắc không được phá | Không để langpack tải từ server đè gói nhúng sẵn làm mất tiếng Việt. Khóa chuỗi thêm mới phải có cả Việt và Anh. Chuỗi thương hiệu giữ theo K1. |
| **Cần sếp xác nhận** | PC: quy tắc "nước khác thì tự English" đã áp chưa (nguồn chỉ ghi "tự sang Việt nếu hệ thống là VN"). |

### K3. Bong bóng chat (mặc định TẮT)
| Mục | Nội dung |
|---|---|
| Mô tả | Bong bóng chat nổi để trả lời nhanh. **Mặc định tắt**, bật trong Cài đặt → Thông báo. |
| Nguồn | Sếp 29/11 17:12; PLAN §5; SPIKE (bong bóng có sẵn trong code gốc). |
| Android | 🟡 Code gốc có sẵn `BubbleActivity`; `SharedConfig.chatBubbles` đọc từ prefs `monika_chatBubbles`, mặc định tắt (hook trong `HOOKS.md`). Chỉ hoạt động Android 11+ ([A7]); máy thấp hơn ẩn tùy chọn, ghi "Cần Android 11+". Chưa có kết quả test. |
| PC | 🟡 Bong bóng nổi `SourceFiles/monigram/monigram_bubble.*`, bật ở Cài đặt → Thông báo (file `tdata/monigram_bubble_on`), mặc định tắt. Chưa có khung chat mini; không hiện đè game toàn màn hình độc quyền (giới hạn Windows). |
| Tiêu chí chấp nhận | (1) Cài mới: bong bóng **không** xuất hiện. (2) Bật trong Cài đặt thì bị tag/nhắn có bong bóng, tắt lại thì hết ngay. (3) Android 11+: trả lời từ bong bóng gửi đúng chat. (4) Android dưới 11: tùy chọn bị ẩn kèm lý do. |
| Quy tắc không được phá | Mặc định luôn TẮT, kể cả sau nâng cấp, reset cài đặt hay gộp upstream (upstream bật sẵn `SDK>=30`, hook phải còn). Hook không được làm crash luồng gốc. |
| **Cần sếp xác nhận** | 3 chế độ (Tắt / Chỉ khi bị tag hoặc reply / Mọi tin riêng) trong PLAN §1 đã làm chưa: nguồn chỉ thấy công tắc bật/tắt. |

### K4. Trung tâm thông báo dạng chuông
| Mục | Nội dung |
|---|---|
| Mô tả | Chuông có badge số chưa đọc. Gộp mọi lần mình bị @tag, bị reply, được thả reaction trên mọi chat. Lọc Tất cả/Tag/Reply/Reaction/Chưa đọc; nhóm Hôm nay/Hôm qua/Cũ hơn; bấm vào mở đúng tin nhắn; vuốt hoặc "Đọc hết" để đánh dấu đã đọc; trạng thái đọc đồng bộ hai chiều với chat. |
| Nguồn | PLAN §1/§3/§4; sếp 29/11 18:53 (kiểu chuông), 30/11 05:19 ("không thấy chuông" nên đã đưa lại). H1 sếp đã test: reply bật cờ `mentioned` (badge @). |
| Android | 🟡 `ActivityCenterFragment`, chuông hiện là menu item ở thanh trên danh sách chat kèm badge đỏ (⬜ sẽ chuyển xuống thanh dưới theo K6), dữ liệu ở SQLite riêng `monika.db` ([A5]). Tab "Hoạt động" ở thanh dưới là màn **khác** (chat có @ chưa đọc). Mức hoàn thiện lọc, backfill, mở đúng tin ở mọi loại chat: chưa có biên bản test. |
| PC | 🟡 `monigram_notify_center.*`, vào từ menu chính, hook ở `window/notifications_manager.cpp`, chỉ lưu trong bộ nhớ. Chưa có chuông trên đầu danh sách chat, chưa lưu bền. |
| Tiêu chí chấp nhận | (1) Dùng 2 tài khoản: tag ra đúng 1 MENTION, reply ra 1 REPLY, reaction ra 1 REACTION, không trùng. (2) Bấm item mở đúng tin ở chat riêng, nhóm, supergroup, kênh có comment, forum. (3) Đọc trong chat thì item đổi đã đọc và ngược lại. (4) Badge chuông khớp số chưa đọc. (5) Android: kill app giữa chừng backfill, mở lại chạy tiếp, không trùng. |
| Quy tắc không được phá | Không sửa schema `cache4.db` của Telegram ([A5]). Tên người/chat lấy lúc hiển thị, không lưu cứng. Mọi bảng có cột `account` (đa tài khoản). Hook chỉ gọi một hàm static, bọc `try/catch`. Chuông phải luôn thấy được ở màn danh sách chat (đã từng bị mất khi gộp nhánh: 30/11). Vị trí (sếp chốt): mục cuối thanh dưới, thay chỗ avatar/Menu cũ, có chấm đỏ số chưa đọc. |

### K5. Giao diện Ocean + dark mode
| Mục | Nội dung |
|---|---|
| Mô tả | Theme mặc định riêng "Monigram Day/Night" (Ocean). Có chế độ tối. Màu lấy từ logo. Không viết lại UI: dùng hệ theme sẵn có của Telegram. |
| Token màu (thiết kế đã duyệt) | Sáng: Ocean `#0758C8` (chỉ cho thứ cần bạn + nút chính), Lagoon `#079CB3`, Emerald `#12BA7A` (chữ trắng trên nền xanh lá dùng `#0B7A52`), Ink `#0E1420`, Slate `#5B6472`, Mist `#F2F4F7`. Gradient chỉ dùng cho logo, vòng tiến độ, nút Soạn. Tối (Ocean Night): nền `#0B0F17`, thẻ `#151B26`, nút `#1F66D9`, chữ nhấn `#6AA2FF`, hoàn thành `#5FE0AE`. Thiết kế: https://claude.ai/artifact/ByVnUbzf3UAR1R4gGUKYdx |
| Android | 🟡 `monika_day.attheme`, `monika_night.attheme` (sinh bằng `scripts/gen-monika-themes.py`), hook `Theme.java`. Font Be Vietnam Pro trong thiết kế **chưa làm** (⬜). |
| PC | 🟡 Theme Ocean qua cơ chế `themesAccentColors` có sẵn (áp một lần, file `tdata/monigram_theme_init`), dark mode theo hệ thống. Chưa build v4. |
| Tiêu chí chấp nhận | (1) Cài mới: mở lên đã là Ocean (sáng hoặc tối theo hệ thống), không phải theme Telegram gốc. (2) Màu nút chính, vòng tiến độ, thẻ khớp token trên. (3) Chữ trên nền màu đạt tương phản dễ đọc cả hai chế độ. (4) Đổi sáng/tối không cần khởi động lại. |
| Quy tắc không được phá | Chỉ đổi màu qua token; không hard-code màu rải rác. Gradient chỉ ở chỗ đã định. Theme mặc định phải còn sau gộp upstream (hook `Theme.java` ở Android). Người dùng vẫn chọn lại được theme khác. |

### K6. Bố cục: thanh dưới đáy, thẻ "Cần bạn", tiến độ
| Mục | Nội dung |
|---|---|
| Mô tả | Đầu màn chính gọn: chữ "Monigram" + **avatar ở góc phải thanh trên**; **bỏ icon ba chấm, bỏ icon tìm kiếm và bỏ luôn khung tìm kiếm trên cùng**. Điều hướng dồn xuống khu ngón cái ở đáy: **Chat · Hoạt động · Soạn · Tìm · Chuông** (Soạn, Tìm là nút hành động). Mục cuối cùng, trước là "Menu"/avatar, nay là **chuông Trung tâm thông báo kèm chấm đỏ số chưa đọc** (sếp chốt 01/12: avatar lên góc phải, chuông xuống thay chỗ avatar cũ). Bấm nút **Tìm** thì **bàn phím tự bật** để gõ ngay. Thẻ "Cần bạn" đầu danh sách chat: số việc cần trả lời + vòng tiến độ "đã xong hôm nay" (đếm cục bộ) + nút Xem, đặt đúng vùng mắt quét đầu tiên, dễ nhìn. |
| Nguồn | Sếp 29/11 16:44 ("làm cả", cần-bạn/việc/menu xuống dưới, trên đầu chỉ còn chữ Monigram), 18:15 ("cứ làm"); chốt 01/12 04:11 (avatar góc phải, bỏ ba chấm + tìm kiếm + khung tìm kiếm, PC làm thẻ Cần bạn, bàn phím tự bật khi bấm Tìm). |
| Android | 🟡 `MonikaTabs`, `MonikaNeedCard`, `MonikaProgress` (hook MainTabsActivity, DialogsActivity, GlassTabView). Tab Hoạt động = chat có @ chưa đọc. Chưa test máy thật. **Việc mới theo chốt 01/12** (⬜): avatar sang góc phải thanh trên, bỏ ba chấm/tìm kiếm/khung tìm, bàn phím tự bật khi bấm Tìm. Còn lại chưa duyệt: thư mục dạng viên thuốc, tô nền tin nhắc đến bạn, glass header cho tab Hoạt động. |
| PC | ⬜ **Có làm** thẻ "Cần bạn" + tiến độ (sếp chốt 01/12), đặt đúng vùng mắt quét; cách bố trí cụ thể trên màn rộng cần thiết kế riêng. |
| Tiêu chí chấp nhận | (1) Header chỉ chữ "Monigram" và avatar góc phải; không còn icon ba chấm, icon tìm kiếm, khung tìm kiếm. (2) 5 mục ở đáy đúng thứ tự, mọi thao tác chính với tới được bằng một tay. (3) Bấm Tìm: bàn phím bật ngay, không cần chạm thêm. (4) Thẻ "Cần bạn" hiện đúng số chat có @/reply chưa đọc, ẩn khi bằng 0, nằm trong vùng nhìn đầu tiên. (5) Chuông ở cuối thanh dưới có chấm đỏ khớp số chưa đọc; không còn chuông ở thanh trên. (6) Mọi chức năng cũ của menu ba chấm và đổi tài khoản nhanh vẫn truy cập được (qua avatar góc phải, cách mở cần xác nhận). |
| Quy tắc không được phá | Hook ở file gốc ngắn, có marker `[MONIKA]`, khai báo trong `HOOKS.md`. Không đưa lại logo Telegram lên header. Không thêm lại khung/icon tìm kiếm trên đầu. |
| **Cần sếp xác nhận** | Avatar góc phải bấm vào thì mở gì (hồ sơ / Cài đặt / menu cũ của ba chấm), và nhấn giữ avatar có đổi tài khoản nhanh như Menu cũ không. |

### K7. Hiệu năng: mở app nhanh hơn bản gốc, ít animation nhưng mượt
| Mục | Nội dung |
|---|---|
| Mô tả | Mở app (cold start) nhanh hơn Telegram gốc; mặc định giảm hiệu ứng nặng nhưng thao tác vẫn mượt (không giật khi cuộn danh sách chat và Trung tâm thông báo). |
| Nguồn | Sếp 01/12 (tăng tốc mở app, giảm animation); PLAN Phase 6 (kiểm độ mượt); mục tiêu chung "mượt hơn bản gốc Telegram" (memory). |
| Android | 🟡 Hook `LiteMode.java` (mặc định ít hiệu ứng nặng, `MonikaPerf`). Phần tăng tốc mở app: code xong, chờ build, chưa đo. |
| PC | ⬜ Chưa có hạng mục. Sếp chốt 01/12: **không làm bo góc cửa sổ**; chỉ cần đẹp mắt, mượt, nhanh, phản hồi nhanh. |
| Tiêu chí chấp nhận (sếp duyệt ngưỡng 01/12: "không chậm hơn, mục tiêu nhanh hơn Telegram gốc cùng máy") | (1) Đo cold start cùng máy, cùng tài khoản, so Telegram bản gốc cùng version upstream: Monigram không chậm hơn, mục tiêu nhanh hơn (trung vị 5 lần). (2) Cuộn danh sách chat và Trung tâm thông báo không rớt khung hình rõ rệt trên máy tầm trung. (3) Giảm animation không làm mất phản hồi thao tác (chạm có phản hồi ngay). |
| Quy tắc không được phá | Mọi tính năng mới không được làm chậm cold start so với mốc đo gần nhất. Không thêm animation nặng mặc định. Người dùng vẫn bật lại hiệu ứng được trong cài đặt. |

### K8. Thông báo bền hơn bản gốc
| Mục | Nội dung |
|---|---|
| Mô tả | Không lỡ thông báo, nhất là tag/reply, so với Telegram chính thức. |
| Nguồn | Mục tiêu chung (memory); PLAN §6 và Phase 6 ("chạy 24 giờ không lỡ tag nào so với Telegram chính thức"). |
| Android | 🟡 Firebase riêng đã tạo, secret `GOOGLE_SERVICES_JSON` (chứa cả 2 package) đã gắn vào CI. **H2 (push FCM có về không) chưa có kết quả test.** Dự phòng theo PLAN: bật mặc định kết nối nền, màn hướng dẫn tắt tối ưu pin Xiaomi/Oppo/Samsung. |
| PC | ⬜ Chưa có hạng mục (chuông ở K4 mới chỉ lưu bộ nhớ). |
| Tiêu chí chấp nhận | (1) Test push: nhắn vào máy khóa màn hình/ở nền, thông báo tới trong thời gian chấp nhận được. (2) 24 giờ chạy liên tục, số tag nhận được bằng Telegram chính thức. (3) Nếu phụ thuộc kết nối nền thì ghi rõ trong Giới thiệu/README. |
| Quy tắc không được phá | Không sửa `google-services.json`/Firebase ngoài secret CI; không commit secret. Hook thông báo bọc `try/catch`. Mọi thay đổi pin/nền phải chạy lại phép thử 24 giờ. |

### K9. Icon, splash, màn chào Monigram
| Mục | Nội dung |
|---|---|
| Mô tả | Logo M (gradient xanh biển → xanh lá, chữ M có nếp máy bay giấy) làm icon, splash, màn chào. Màn chào có slogan tiếng Việt/Anh. |
| Nguồn | `monika/logo.svg` (SVG gốc do sếp đưa); sếp 30/11 (màn chào, viền trắng icon), 01/12 (splash). |
| Android | 🟡 Icon sinh bằng `node scripts/gen-monika-icons.js` từ `monika/logo.svg`; adaptive icon đã bỏ viền trắng `icon_background_clip`; splash Android 12+ `monika_splash.xml` (xem `monika/SPLASH.md`); màn chào/đăng nhập chữ Monigram + quả cầu Ocean + chữ M. Android 11 trở xuống chỉ có nền đơn sắc (giới hạn hệ điều hành). |
| PC | 🟡 Icon M từ `monika/logo.svg` (winrc); màn chào logo M + nền Ocean + slogan, nút ngôn ngữ góc phải. ⬜ Việc mới (sếp 01/12): **thay cả icon nhỏ ở khay hệ thống** (góc phải dưới Windows, lúc Monigram ẩn/thu nhỏ) bằng logo Monigram. |
| Tiêu chí chấp nhận | (1) Icon launcher, icon thông báo, splash, màn chào đều là logo M, không còn máy bay giấy Telegram. (2) Icon không viền trắng. (3) Splash hiện đúng ở Android 12+ ở cả sáng/tối. (4) PC: icon khay hệ thống là logo M, rõ ở cả nền khay sáng và tối, cả khi có huy hiệu chưa đọc. |
| Quy tắc không được phá | Nguồn logo duy nhất là `monika/logo.svg`; đổi logo thì sinh lại bằng script, không sửa tay từng icon. Không dùng logo/ảnh Telegram trong build (kể cả icon khay và icon trạng thái chưa đọc/tắt tiếng của PC). |
| Android tối thiểu | **Android 6.0 (API 23)** trở lên (sếp chốt 01/12). Mọi tính năng key phải chạy hoặc tự ẩn có lý do trên Android 6 đến 10 (vd. bong bóng chỉ Android 11+, splash chỉ Android 12+). |

### K10. Đồng bộ Android và PC
| Mục | Nội dung |
|---|---|
| Mô tả | Bản PC phải đủ tính năng như Android (sếp tự dùng). Mỗi key có hành vi, tên gọi, chuỗi chữ và mặc định **giống nhau** giữa hai nền tảng, trừ chỗ giới hạn nền tảng đã ghi trong file này. |
| Nguồn | Sếp 29/11 19:10 ("đầy đủ tính năng như bản android"); memory (mục tiêu chung). |
| Trạng thái | Android đi trước. PC thiếu: thẻ "Cần bạn", tiến độ, chuông trên đầu danh sách, lưu bền thông báo, hiệu năng, thông báo bền (xem từng key). |
| Tiêu chí chấp nhận | (1) Cột trạng thái Android và PC trong bảng tổng quan không lệch quá một bậc sau mỗi đợt. (2) Mỗi PR đổi một key ở một nền tảng ghi kèm: "đã/chưa làm bên kia" và mở việc theo dõi. (3) Mặc định (bong bóng tắt, ngôn ngữ, theme) giống nhau. |
| Quy tắc không được phá | Không phát hành tính năng key chỉ ở một bên mà không ghi trạng thái lệch ở file này. Chuỗi Việt/Anh dùng chung nội dung. |

### K11. Gói Free / Công việc+ (kế hoạch trả phí)
| Mục | Nội dung |
|---|---|
| Mô tả | Mục tiêu kinh doanh: bán cho doanh nghiệp qua Google Play. Free: đủ tính năng lõi (K1 đến K9). Gói trả phí tên **"Công việc+"** (sếp chốt 01/12; PLAN cũ gọi "Monika Plus", trong tài liệu này "Plus" chỉ gói này) (thuê bao tháng/năm qua Google Play Billing): bộ giao diện cao cấp (nhiều theme, màu nhấn, icon thay thế), tag @all (chỉ admin, chia lô, hộp xác nhận số người), backup chat + file lên Google Drive/OneDrive (tăng dần, chạy tiếp được, quyền hẹp `drive.file`/App Folder). |
| Nguồn | PLAN §0 [A9..A12], §10B, Phase 8 đến 12. Sếp chưa trả lời Q7 (giá/dùng thử) và Q8 (bán license B2B ngoài Play). |
| Trạng thái | Android ⬜ (chưa làm gì ở Phase 8 đến 12). PC/Web/iOS ➖: PLAN chỉ nói Android. |
| Tiêu chí chấp nhận | Theo PLAN: mua thử bằng license tester thì Plus mở, hủy/hết hạn thì khóa, cài lại thì khôi phục; theme Plus đổi tức thì; @all trên nhóm 300 người đủ lô, không flood; backup 1 chat 10.000 tin + 1 GB, kill giữa chừng chạy tiếp không trùng. |
| Quy tắc không được phá | Mọi tính năng Plus nằm trong `org.telegram.monika.plus`, mở khóa qua một lớp duy nhất `Entitlement.isPlus()` ([A10]). Không thu phí tính năng lõi (K1 đến K9). Không có server riêng ở bản đầu (nếu cần: Cloudflare Worker gói miễn phí). Plus gắn tài khoản Google Play, không gắn tài khoản Telegram. Liệt kê mọi hình thức kiếm tiền trong mô tả store. |
| Giá và dùng thử | **30.000đ/tháng, dùng thử 14 ngày** (sếp chốt 01/12: "chi phí chỉ 30k / tháng"; dùng thử 14 ngày tin 04:13). Giá năm: chưa có, cần sếp xác nhận nếu có gói năm. Định vị: ứng dụng nhanh, tốt cho công việc, hướng tới công ty nhỏ chưa dùng hệ thống SME. |
| **Cần sếp xác nhận** | Có gói năm và giá năm không; có làm PC/iOS cho Công việc+ không; kênh bán B2B ngoài Play (Q8); loại tài khoản Play (Q6). Tên gói, giá tháng, dùng thử đã chốt. Lưu ý: tên mã trong code vẫn là `org.telegram.monika.plus` / `Entitlement.isPlus()` (không đổi, theo [A2]); chỉ tên hiển thị là "Công việc+". |

### K12. Tuân thủ Telegram API và nguồn mở
| Mục | Nội dung |
|---|---|
| Mô tả | Dùng `api_id`/`api_hash` riêng, Firebase riêng, keystore riêng; tên và logo không gây nhầm với Telegram; mã nguồn công khai theo GPL-2.0; ghi công bản gốc. |
| Nguồn | PLAN [A6], §10, §10A; README upstream (4 yêu cầu của Telegram). H3 đã test: không có cảnh báo "unofficial client" (29/11). |
| Android | 🟡 `MONIKA_API_ID`, `MONIKA_API_HASH`, `GOOGLE_SERVICES_JSON` là secret CI, không commit. Chưa có keystore release riêng, chưa công khai/Google Play. |
| PC | 🟡 `MONIKA_API_ID/HASH` là Repository secrets của `monigram-pc`; thiếu secret thì CI rơi về key TEST (có `::warning::` ở bước "API credentials."). |
| Tiêu chí chấp nhận | (1) Build release dùng key thật, log CI không còn cảnh báo key TEST. (2) Repo không chứa secret. (3) Giấy phép GPL-2.0 và ghi công còn nguyên. (4) Mục Giới thiệu có đúng dòng đã chốt ở K1. |
| Quy tắc không được phá | Không commit secret/keystore. Không cản sponsored messages, không can thiệp chức năng cốt lõi, không dùng dữ liệu để train AI. Theo dõi email liên hệ của `api_id`. Cảnh báo nếu Telegram bắt đầu gắn nhãn unofficial thì quay lại cổng go/no-go B2B. |

### K13. Kiến trúc fork, diff tối thiểu, đồng bộ upstream
| Mục | Nội dung |
|---|---|
| Mô tả | Android: fork DrKLO/Telegram. PC: fork tdesktop (C++/Qt). Code mới ở package/thư mục riêng; file gốc chỉ chèn hook ngắn có marker để gộp bản Telegram mới ít xung đột nhất. |
| Quy tắc Android | Code mới ở `org.telegram.monika`; hook 1 đến 3 dòng, có `// [MONIKA]`, khai báo trong `monika/HOOKS.md`; không refactor/format lại/đổi tên trong code gốc ([A2]); `bash scripts/check-hooks.sh` phải OK trước khi push; `sync-upstream.yml` gộp upstream hàng tuần (PR draft). |
| Quy tắc PC | Code mới ở `Telegram/SourceFiles/monigram/`; làm theo `AGENTS.md`. Tên commit thuần chữ, không thêm trailer `Co-Authored-By`. |
| CI | Build hoàn toàn trên GitHub Actions. Android: dùng `-PciAbis`, **không** dùng `-Pandroid.injected.build.abi` (APK bị gắn `testOnly`); push chạy compile-check (~5 phút) và build APK (~55 phút). PC: `monigram-win.yml` (build đầy đủ ~2,5 giờ) chỉ chạy khi commit có chuỗi `[full-build]` hoặc dispatch tay; `monigram-win-check.yml` chạy với push khác; không ghi chữ `[full-build]` trong thân commit nếu không muốn build đầy đủ. |
| Android | ✅ Hook có `HOOKS.md` + `check-hooks.sh` + CI. |
| PC | 🟡 Có thư mục riêng và CI; chưa có cơ chế khai báo hook tương đương `HOOKS.md` (cần sếp xác nhận có làm không). |
| Tiêu chí chấp nhận | Mỗi lần gộp upstream: xung đột chỉ nằm ở file có hook; `check-hooks.sh` xanh; CI xanh; smoke test tay (đăng nhập, tag thử, bấm chuông, bong bóng). |
| Quy tắc không được phá | Hành động đụng nhiều hơn hook thì dừng và hỏi sếp trước. |

---

## 3. Ý tưởng chưa được sếp duyệt (KHÔNG phải key, không được coi là chuẩn)

| Ý tưởng | Tình trạng |
|---|---|
| Quét virus file tải về | Mới nghiên cứu (29/11), chưa duyệt làm. VirusTotal public API cấm dùng thương mại; Safe Browsing chỉ non-commercial; abuse.ch/ClamAV chưa xác nhận quyền nhúng. Đề xuất giai đoạn 1: cảnh báo đuôi file nguy hiểm + dẫn APK sang Play Protect. |
| Thư mục dạng viên thuốc ở đáy, gom Cài đặt còn 3 nhóm | Trong thiết kế, chưa làm. |
| Tô nền tin nhắn nhắc đến bạn | Trong thiết kế, chưa làm. |
| Font Be Vietnam Pro | Trong thiết kế, chưa làm. |
| Trả lời nhanh 1 chạm (Đã nhận/Đang làm/Xong), "Nhắc lại sau", Chế độ tập trung | Ý tưởng HOOK trong thiết kế, chưa duyệt làm. |

## 4. Lỗi đã biết, chưa thuộc key nào

- Lỗi ở bước nhập mật khẩu hai lớp khi đăng nhập (Android, 30/11): nghi lỗi phía server (`RPC_CALL_FAIL`), chưa xác nhận.
- Chưa có kết quả test máy thật cho: push FCM (H2), bong bóng, ngôn ngữ, thanh dưới/thẻ "Cần bạn", chuông.

## 5. Tổng hợp quyết định và câu hỏi còn mở

**Đã chốt (sếp trả lời 01/12/2026 04:11):**

| # | Quyết định | Key |
|---|---|---|
| D1 | Avatar ở góc phải thanh trên; bỏ icon ba chấm, bỏ icon tìm kiếm, bỏ luôn khung tìm kiếm trên cùng. | K6 |
| D2 | Bản PC có làm thẻ "Cần bạn" + tiến độ, đặt đúng vùng mắt quét, dễ nhìn. | K6, K10 |
| D3 | Chuẩn tốc độ: không chậm hơn, mục tiêu nhanh hơn Telegram gốc cùng máy. | K7 |
| D4 | Android tối thiểu 6.0 (API 23). | K9 |
| D5 | Tên gói trả phí hiển thị: "Công việc+". | K11 |
| D6 | Bấm nút Tìm thì bàn phím tự bật. | K6 |
| D7 | PC thay cả icon nhỏ ở khay hệ thống bằng logo Monigram. | K9 |
| D9 | Dòng Giới thiệu: "Ứng dụng không chính thức, phát triển bởi AowVN, sử dụng Telegram API". | K1, K12 |
| D10 | Công việc+: 30.000đ/tháng, dùng thử 14 ngày. | K11 |
| D11 | Chuông thông báo ở cuối thanh dưới thay chỗ avatar cũ, có chấm đỏ số chưa đọc. | K4, K6 |
| D8 | PC không làm bo góc cửa sổ; cần đẹp mắt, mượt, nhanh, phản hồi nhanh. | K7 |

**Còn mở, cần sếp xác nhận:**

| # | Câu hỏi | Key |
|---|---|---|
| Q-b | Avatar góc phải bấm vào mở gì, có nhấn giữ đổi tài khoản không? | K4, K6 |
| Q-c | 3 chế độ bong bóng có bắt buộc không (nguồn chỉ thấy công tắc bật/tắt)? | K3 |
| Q-d | PC: quy tắc "nước khác tự English" đã áp chưa? | K2 |
| Q-e | Có gói năm/giá năm không; kênh bán B2B ngoài Play; loại tài khoản Play; "Công việc+" có làm cho PC/iOS không. | K11 |
| Q-f | Có đưa quét virus vào danh sách key không? | Mục 3 |
| Q-g | PC có cần cơ chế khai báo hook như `HOOKS.md` không? | K13 |

## 6. Nhật ký thay đổi

| Ngày | Thay đổi | Người duyệt |
|---|---|---|
| 01/12/2026 | Tạo tài liệu v1 từ PLAN.md, project memory, các thread và repo. | Chờ sếp duyệt |
| 01/12/2026 | v1.1: ghi 8 quyết định D1 đến D8 của sếp (avatar/bỏ tìm kiếm, PC thẻ Cần bạn, ngưỡng tốc độ, Android 6.0, tên "Công việc+", bàn phím tự bật, icon khay PC, không bo góc PC). | Sếp (04:11 UTC) |
| 01/12/2026 | v1.2: chốt dòng Giới thiệu (phát triển bởi AowVN) và dùng thử 14 ngày; giá còn chờ xác nhận. | Sếp (04:13 UTC) |
| 01/12/2026 | v1.3: chốt chuông ở cuối thanh dưới thay Menu cũ (chấm đỏ) và giá Công việc+ 30.000đ/tháng, dùng thử 14 ngày. | Sếp (03:46 và 04:12 UTC) |
