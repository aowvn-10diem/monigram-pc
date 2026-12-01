# Giao thức làm việc giữa phiên OpenCode và điều phối viên (qua GitHub)

Tài liệu này mô tả cách phiên OpenCode (thi công) và điều phối viên (Claude) phối hợp **chỉ qua GitHub**: Issue, nhãn, nhánh, PR, comment. Sếp (Bình Minh, chủ dự án) quyết định những gì cần quyết định. Viết bằng tiếng Việt; giữ ngắn.

## 1. Vai trò

| Ai | Làm gì |
|---|---|
| Sếp (chủ dự án) | Quyết định hướng, duyệt chỗ gắn `needs-owner`, merge PR. |
| Điều phối viên (Claude) | Tạo Issue giao việc, review PR bằng comment, theo dõi trạng thái, cập nhật `docs/KEY-FEATURES.md` khi cần. |
| Phiên OpenCode | Nhận Issue, làm trên nhánh riêng, mở PR draft, báo trạng thái bằng comment ngắn. Không tự đổi phạm vi. |

## 2. Nhãn (đã tạo sẵn trong repo)

| Nhãn | Nghĩa | Ai gắn |
|---|---|---|
| `task` | Việc được giao, sẵn sàng làm | Điều phối viên |
| `in-progress` | OpenCode đang làm (mỗi lúc chỉ một Issue) | OpenCode khi nhận việc |
| `needs-review` | Có PR, chờ điều phối viên review | OpenCode khi mở PR |
| `blocked` | Bị chặn bởi thứ không phải sếp quyết (build hỏng, thiếu thông tin kỹ thuật, phụ thuộc Issue khác) | Bên nào gặp |
| `needs-owner` | Cần sếp quyết định hoặc cấp thứ chỉ sếp có (secret, tài khoản, chọn hướng) | Bên nào gặp |
| `done` | Xong, đã kiểm, đã merge hoặc đã chốt | Điều phối viên |

Chuyển nhãn: `task` → `in-progress` → `needs-review` → `done`. Khi đổi trạng thái thì **gỡ nhãn cũ**. `blocked` và `needs-owner` gắn thêm, gỡ khi đã giải quyết.

## 3. Issue giao việc

Điều phối viên viết Issue theo khung này; OpenCode không bắt đầu nếu thiếu mục 2 hoặc 3 (hỏi lại bằng comment, gắn `blocked`):

```
## Mục tiêu
(1-3 câu)
## Tiêu chí chấp nhận
(gạch đầu dòng, kiểm được; ghi key liên quan trong docs/KEY-FEATURES.md, ví dụ K4)
## Nhánh nền
(nhánh để tách ra và đích của PR)
## Giới hạn
(không đụng gì; số lần build tối đa; file/thư mục được sửa)
```

Nhận việc: gắn `in-progress`, comment một dòng `Nhận việc. Dự kiến: <...>.`

## 4. Nhánh và PR

- Nhánh: `claude/issue-<số>-<slug-ngắn>`, ví dụ `claude/issue-12-notify-bell`. Tiền tố `claude/` là **bắt buộc**, vì CI của repo chỉ kích hoạt trên nhánh `claude/**` (xem mục 7). Tên này chỉ là quy ước kích hoạt CI, không có nghĩa khác.
- Mỗi Issue một nhánh, một PR. Tách từ **nhánh nền ghi trong Issue**, đừng giả định `master`/`dev` đã có đủ code hay CI, vì một số PR nền chưa được gộp.
- Mở PR **draft** sớm khi đã có commit đầu để điều phối viên theo dõi được. PR đích là nhánh nền ghi trong Issue.
- Tiêu đề PR: `#<số> <tóm tắt ngắn>`. Thân PR bắt đầu bằng `Closes #<số>` và dùng mẫu ở `.github/PULL_REQUEST_TEMPLATE.md`.
- Commit nhỏ, thông điệp rõ. Đừng nhét chuỗi kích hoạt build (mục 7) vào thông điệp khi chưa muốn build đó.
- Không force-push lên nhánh đã có review trừ khi điều phối viên yêu cầu.

### Mẫu mô tả PR

```
## Làm gì
## Đã kiểm gì
(lệnh/check đã chạy và kết quả; link run CI nếu có)
## Chỗ chưa chắc
(nói thẳng; không có thì ghi "không")
## Minh họa giao diện
(bắt buộc nếu đổi giao diện: ảnh chụp màn hình hoặc clip thật, dán trực tiếp vào PR)
```

Ghi chú: bot kiểm bằng chứng PR chỉ khớp chữ trong thân PR nên **không thay thế** việc đính kèm ảnh/clip thật. Đổi giao diện mà không có ảnh/clip thật là chưa xong.

## 5. Báo trạng thái

- Dùng **comment ngắn** (tối đa 5 dòng) trong Issue, không nhắn dài. Mẫu: `Trạng thái: <...> | Tiếp: <...> | Cần: <không / điều gì>`.
- Chỉ comment ở mốc: nhận việc, mở PR, CI xong (xanh/đỏ + một dòng lỗi), bị chặn, cần sếp, xong.
- Không dán log dài vào comment; trích 5-10 dòng cuối của lỗi, kèm link run.
- **Lưu ý:** điều phối viên được báo khi có hoạt động trên **PR**; hoạt động trên Issue có thể không tự đánh thức điều phối viên. Vì vậy các mốc quan trọng (xong, `blocked`, `needs-owner`) hãy comment ở PR nếu đã có PR, và gắn nhãn đúng.

## 6. Review và chỗ cần sếp

- Điều phối viên review bằng comment trên PR. OpenCode sửa đúng các điểm được nêu, push, rồi trả lời mỗi điểm một dòng. Không mở rộng phạm vi trong lúc sửa.
- Cần sếp quyết (hướng thiết kế, chi phí, chữ hiển thị, pháp lý, thứ chưa có trong tài liệu): gắn `needs-owner`, comment **một câu hỏi** kèm phương án khuyến nghị và hệ quả mỗi phương án. Làm tiếp phần không phụ thuộc, đừng đợi.
- Không chắc về dữ kiện (số, đường dẫn, cấu hình): hỏi hoặc ghi rõ "chưa chắc", đừng đoán.

## 7. Build và CI

Mọi build chuẩn chạy trên **GitHub Actions** (Windows x64). Hai workflow Monigram nằm ở nhánh PR #1 (`claude/project-thread-rzdgxi`) chưa gộp vào `dev`, nên chỉ có trên nhánh tách từ đó.

| Workflow | Khi nào chạy | Thời gian | Dùng để |
|---|---|---|---|
| `monigram-win-check.yml` | Push lên `claude/**` hoặc `monigram` mà thông điệp commit **không** chứa `[full-build]`; hoặc chạy tay | ~30-40 phút | Biên dịch riêng các `.cpp` đã đổi. **Chạy cái này trước.** |
| `monigram-win.yml` | Push có chuỗi `[full-build]` trong thông điệp commit; hoặc chạy tay | ~2,5 giờ | Build Windows đầy đủ, ra `Monigram.exe` |

Quy tắc đã học:
- Build đầy đủ rất tốn: chỉ kích hoạt khi compile check đã xanh và đã gom hết thay đổi. **Không viết chữ `[full-build]` trong thân commit khi không muốn build đầy đủ** (từng vô tình kích hoạt).
- Push liên tiếp lên cùng nhánh sẽ **hủy compile check đang chạy**: chờ check xong rồi mới push tiếp.
- Push chỉ đổi `*.md` hoặc `docs/**` không chạy CI.
- Compile check so với commit build đầy đủ xanh gần nhất (biến `CHECK_BASE` trong workflow); cập nhật khi có build đầy đủ xanh mới, và chỉ khi Issue yêu cầu.
- Secret `MONIKA_API_ID`, `MONIKA_API_HASH` phải là **Repository secrets** của repo này. Thiếu thì CI dùng key test và in cảnh báo trong bước "API credentials." Đừng sửa cách workflow đọc chúng khi Issue không yêu cầu.
- Lỗi đã gặp: breakpad cần ATL → đặt `SKIP_DUMPSYMS=1`; MSBuild `/MP` hết heap → dùng `Ninja Multi-Config` với `--parallel 3`. Đừng đổi lại hai thiết lập này.
- Lấy exe/log: dùng `gh` đọc đuôi log của run. Việc gửi file cho sếp do điều phối viên lo.

## 8. Bí mật (tuyệt đối)

- **Không commit secret**: API id/hash, `google-services.json`, keystore, token, mật khẩu, file `.env`. Không dán chúng vào Issue, PR, comment hay log.
- Secret chỉ nằm trong GitHub Secrets của repo. Cần thêm hoặc đổi secret: gắn `needs-owner`, nói tên secret cần, không nói giá trị.
- Lỡ commit hoặc lộ secret: dừng, gắn `needs-owner`, báo tên secret và commit. Sếp sẽ xoay khóa; đừng tự viết lại lịch sử khi chưa được yêu cầu.

## 9. Tiết kiệm và subagent

- Quy tắc chi tiết nằm ở `AGENTS.md` (không canh build liên tục, đọc đuôi log, gom thay đổi, xong đúng yêu cầu thì dừng).
- Mỗi Issue có thể ghi giới hạn số lần build. Chạm giới hạn: dừng, comment, gắn `blocked`.

## 10. Xong là khi nào

Một Issue xong khi: (1) mọi tiêu chí chấp nhận đạt và kiểm được; (2) check CI liên quan xanh; (3) nếu chạm một key K, đã cập nhật cột trạng thái trong `docs/KEY-FEATURES.md` cùng PR; (4) PR có minh họa nếu đổi giao diện; (5) mô tả PR ghi rõ chỗ chưa chắc. Đạt đủ thì gắn `needs-review` và **dừng**, không làm thêm tính năng ngoài Issue.
