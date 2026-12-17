# W04 – Mô hình hóa thiết bị ngoại vi MMIO tùy chỉnh trên QEMU RISC-V

## 1. Tổng quan

- **Giai đoạn:** Phase 2 – Mô phỏng hệ thống (QEMU & gem5).
- **Tuần:** W04 (14/12/2026 – 20/12/2026).
- **Mốc:** M2 – QEMU Custom Peripheral Modeling.
- **Intern A:** Simulation, Modeling & Agent Lead.
- **Intern B:** RTL, SoC & Verification Lead.

### Mục tiêu

Xây dựng và tích hợp một thiết bị ngoại vi MMIO (Memory-Mapped I/O) tùy chỉnh vào môi trường mô phỏng QEMU RISC-V.

Thiết bị cho phép firmware bare-metal giao tiếp với phần cứng mô phỏng thông qua các thanh ghi được ánh xạ vào không gian địa chỉ bộ nhớ.

Thông qua nhiệm vụ này, thực hiện tìm hiểu kiến trúc mô hình hóa thiết bị trong QEMU, xây dựng cơ chế đọc/ghi thanh ghi MMIO và kiểm thử hoạt động của thiết bị bằng chương trình C.

---

## 2. Kiến trúc hệ thống

Mô hình hoạt động dự kiến:

```text
             Firmware Bare-metal
                  (C Driver)
                      |
                      |
                MMIO Read/Write
                      |
                      v
             Custom MMIO Device
               (QEMU Device)
                      |
                      |
                MemoryRegion
                      |
                      v
               QEMU RISC-V
                 virt Machine
                      |
                      v
              Simulated Hardware
```

### Vai trò của từng thành phần

- **Firmware:** Chương trình C thực hiện thao tác đọc/ghi các thanh ghi của thiết bị.
- **MMIO:** Cơ chế giao tiếp giữa CPU và thiết bị thông qua địa chỉ bộ nhớ.
- **Custom MMIO Device:** Mô hình thiết bị ngoại vi được xây dựng trong QEMU.
- **QEMU RISC-V virt:** Môi trường mô phỏng CPU, bộ nhớ và các thiết bị ngoại vi.

---

## 3. Phân công nhiệm vụ

### 3.1. Intern A – Simulation, Modeling & Agent Lead

Phụ trách xây dựng và tích hợp mô hình thiết bị ngoại vi vào QEMU.

Các nhiệm vụ:

1. Tìm hiểu cấu trúc source code QEMU.
2. Nghiên cứu cơ chế mô hình hóa thiết bị ngoại vi.
3. Thiết kế chức năng và giao diện thanh ghi của thiết bị.
4. Xác định địa chỉ MMIO và kích thước vùng địa chỉ.
5. Xây dựng Device Model bằng C trong QEMU.
6. Cài đặt các hàm xử lý đọc và ghi thanh ghi.
7. Đăng ký và tích hợp thiết bị vào QEMU RISC-V virt.
8. Cập nhật Device Tree nếu cần thiết.
9. Phối hợp với Intern B để tích hợp và kiểm thử thiết bị.

### 3.2. Intern B – RTL, SoC & Verification Lead

Phụ trách xây dựng firmware điều khiển và kiểm thử thiết bị.

Các nhiệm vụ:

1. Tìm hiểu cơ chế truy cập MMIO từ chương trình C.
2. Phối hợp với Intern A để thống nhất Register Map.
3. Xây dựng driver C đọc/ghi các thanh ghi MMIO.
4. Xây dựng chương trình kiểm thử chức năng thiết bị.
5. Kiểm tra dữ liệu đầu vào và kết quả đầu ra.
6. Xây dựng các trường hợp kiểm thử hợp lệ và không hợp lệ.
7. Phân tích kết quả và phối hợp debug với Intern A.

---

## 4. Thiết kế thiết bị ngoại vi dự kiến

Đề xuất xây dựng một thiết bị tính toán số học đơn giản (Custom Arithmetic MMIO Peripheral).

Thiết bị thực hiện phép tính trên hai giá trị đầu vào và trả về kết quả thông qua các thanh ghi MMIO.

### 4.1. Chức năng

- Nhận dữ liệu đầu vào A và B.
- Nhận lệnh điều khiển từ firmware.
- Thực hiện phép toán được lựa chọn.
- Cập nhật trạng thái hoạt động.
- Trả kết quả cho firmware.

### 4.2. Register Map đề xuất

| Offset | Tên thanh ghi | Chức năng |
|---|---|---|
| 0x00 | REG_A | Dữ liệu đầu vào A |
| 0x04 | REG_B | Dữ liệu đầu vào B |
| 0x08 | REG_CTRL | Thanh ghi điều khiển |
| 0x0C | REG_STATUS | Thanh ghi trạng thái |
| 0x10 | REG_RESULT | Thanh ghi kết quả |

### 4.3. Địa chỉ MMIO dự kiến

```text
DEVICE_BASE = 0x10020000

0x10020000 : REG_A
0x10020004 : REG_B
0x10020008 : REG_CTRL
0x1002000C : REG_STATUS
0x10020010 : REG_RESULT
```

Địa chỉ trên là đề xuất ban đầu. Cần kiểm tra vùng địa chỉ không bị trùng với thiết bị khác trên QEMU virt trước khi tích hợp.

**Lưu ý:** Register Map, các bit điều khiển và chức năng cuối cùng sẽ được hai Intern thống nhất trước khi triển khai.

---

## 5. Quy trình triển khai

Quá trình thực hiện được chia thành 6 giai đoạn.

### Giai đoạn 1: Tìm hiểu kiến trúc QEMU và MMIO

**Người thực hiện chính: Intern A**

Nội dung:

1. Tìm hiểu cấu trúc source code QEMU.
2. Khảo sát các thiết bị ngoại vi có sẵn trong QEMU.
3. Tìm hiểu cơ chế xây dựng System Bus Device.
4. Nghiên cứu các thành phần:
   - `SysBusDevice`: Cấu trúc thiết bị trên System Bus.
   - `MemoryRegion`: Khai báo vùng địa chỉ bộ nhớ của thiết bị.
   - `MemoryRegionOps`: Định nghĩa các thao tác đọc/ghi MMIO.
5. Tìm hiểu cách QEMU ánh xạ vùng MMIO vào không gian địa chỉ vật lý.

**Kết quả:** Nắm được quy trình xây dựng một thiết bị ngoại vi mới trong QEMU.

### Giai đoạn 2: Phân tích và thiết kế thiết bị

**Người thực hiện: Intern A phối hợp với Intern B**

Nội dung:

1. Xác định chức năng của thiết bị ngoại vi.
2. Xây dựng sơ đồ hoạt động của thiết bị.
3. Thiết kế Register Map.
4. Xác định Base Address và kích thước vùng MMIO.
5. Xác định ý nghĩa từng thanh ghi và các bit điều khiển.
6. Thống nhất giao diện giữa Device Model và Firmware Driver.

**Kết quả:**
- Tài liệu đặc tả thiết bị.
- Register Map.
- Giao diện MMIO thống nhất giữa hai Intern.

### Giai đoạn 3: Xây dựng mô hình thiết bị trong QEMU

**Người thực hiện chính: Intern A**

Nội dung:

1. Tạo mã nguồn Device Model bằng C.
2. Khai báo cấu trúc thiết bị.
3. Khai báo các thanh ghi nội bộ.
4. Xây dựng hàm xử lý đọc thanh ghi.
5. Xây dựng hàm xử lý ghi thanh ghi.
6. Khai báo `MemoryRegionOps`.
7. Khởi tạo vùng MMIO bằng `MemoryRegion`.
8. Đăng ký thiết bị với hệ thống QEMU.

**Kết quả:** Có mô hình thiết bị ngoại vi với khả năng xử lý các thao tác đọc/ghi thanh ghi.

### Giai đoạn 4: Xây dựng Firmware Driver và Test

**Người thực hiện chính: Intern B**

Nội dung:

1. Xây dựng các macro truy cập địa chỉ thanh ghi MMIO.
2. Viết hàm driver đọc/ghi thanh ghi.
3. Viết chương trình cấu hình dữ liệu đầu vào.
4. Viết chương trình gửi lệnh điều khiển.
5. Viết chương trình đọc trạng thái thiết bị.
6. Viết chương trình đọc kết quả.
7. Xây dựng các trường hợp kiểm thử.

**Kết quả:** Có firmware C để giao tiếp và kiểm tra chức năng của thiết bị.

### Giai đoạn 5: Tích hợp và kiểm thử trên QEMU

**Người thực hiện: Intern A và Intern B**

Nội dung:

1. Tích hợp thiết bị vào QEMU RISC-V virt.
2. Ánh xạ vùng MMIO vào địa chỉ đã thống nhất.
3. Cập nhật Device Tree nếu cần thiết.
4. Build lại QEMU.
5. Build firmware driver bằng RISC-V GNU Toolchain.
6. Khởi chạy QEMU với thiết bị ngoại vi tùy chỉnh.
7. Thực hiện các thao tác đọc/ghi thanh ghi.
8. Đối chiếu kết quả thực tế với kết quả mong đợi.
9. Debug nếu xảy ra lỗi.

**Kết quả:** Firmware có thể giao tiếp với thiết bị ngoại vi được mô phỏng trên QEMU.

### Giai đoạn 6: Hoàn thiện và Demo

**Người thực hiện: Intern A và Intern B**

Nội dung:

1. Kiểm tra lại toàn bộ chức năng thiết bị.
2. Xác nhận các trường hợp kiểm thử.
3. Ghi nhận kết quả PASS/FAIL.
4. Chụp ảnh màn hình quá trình thực thi.
5. Hoàn thiện tài liệu kỹ thuật.
6. Chuẩn bị demo thiết bị ngoại vi MMIO trên QEMU.

**Kết quả:** Hoàn thành demo thiết bị ngoại vi tùy chỉnh hoạt động trên QEMU RISC-V.

---

## 6. Kế hoạch phối hợp giữa hai Intern

| Thứ tự | Intern A | Intern B |
|---|---|---|
| 1 | Tìm hiểu QEMU Device Model | Tìm hiểu cơ chế truy cập MMIO |
| 2 | Thiết kế chức năng và Register Map | Góp ý, thống nhất Register Map |
| 3 | Xây dựng Device Model | Xây dựng Firmware Driver |
| 4 | Tích hợp thiết bị vào QEMU | Xây dựng Test Case |
| 5 | Cung cấp môi trường QEMU có thiết bị | Chạy firmware và kiểm thử |
| 6 | Debug Device Model | Debug Driver và phân tích kết quả |
| 7 | Phối hợp hoàn thiện Demo | Phối hợp hoàn thiện Demo |

**Nguyên tắc phối hợp:**

- Intern A cần thống nhất giao diện thanh ghi trước khi Intern B triển khai driver chính thức.
- Sau khi Register Map được thống nhất, hai Intern có thể phát triển song song.
- Trong giai đoạn tích hợp, hai Intern cùng kiểm tra tính tương thích giữa Device Model và Firmware Driver.

---

## 7. Sản phẩm đầu ra (Deliverables)

| STT | Sản phẩm | Người phụ trách |
|---|---|---|
| 1 | Tài liệu thiết kế và Register Map | Intern A |
| 2 | Mã nguồn Custom MMIO Device Model | Intern A |
| 3 | Thiết bị được tích hợp vào QEMU RISC-V virt | Intern A |
| 4 | Firmware C Driver | Intern B |
| 5 | Bộ kiểm thử chức năng | Intern B |
| 6 | Kết quả kiểm thử tích hợp | Intern A + B |
| 7 | Demo thiết bị ngoại vi MMIO trên QEMU | Intern A + B |
| 8 | Tài liệu báo cáo và hướng dẫn sử dụng | Intern A + B |

---

## 8. Tiêu chí hoàn thành (Definition of Done)

- [ ] Xây dựng được Custom MMIO Device Model.
- [ ] QEMU build thành công sau khi tích hợp thiết bị.
- [ ] Thiết bị được khởi tạo khi chạy QEMU.
- [ ] Vùng địa chỉ MMIO được ánh xạ chính xác.
- [ ] Firmware có thể đọc và ghi các thanh ghi.
- [ ] Các chức năng của thiết bị hoạt động đúng.
- [ ] Các trường hợp kiểm thử đạt kết quả mong đợi.
- [ ] Demo thành công trên QEMU RISC-V.
- [ ] Hoàn thiện tài liệu kỹ thuật và kết quả thực nghiệm.

---

## 9. Tài liệu tham khảo

- [QEMU Documentation](https://www.qemu.org/docs/master/)
- [QEMU Source Code](https://github.com/qemu/qemu)
- [QEMU System Emulation](https://www.qemu.org/docs/master/system/)
- [QEMU Device Emulation Documentation](https://www.qemu.org/docs/master/devel/qdev-api.html)

---

## 10. Kết luận

Nhiệm vụ W04 tập trung vào việc mở rộng khả năng mô phỏng phần cứng của QEMU thông qua xây dựng một thiết bị ngoại vi MMIO tùy chỉnh.

Intern A chịu trách nhiệm mô hình hóa và tích hợp thiết bị vào QEMU, trong khi Intern B phát triển firmware driver và kiểm thử chức năng.

Thông qua quá trình phối hợp, mục tiêu cuối cùng là xây dựng thành công một hệ thống trong đó firmware bare-metal có thể giao tiếp với thiết bị ngoại vi tùy chỉnh thông qua MMIO trên môi trường mô phỏng QEMU RISC-V.

---

## 11. Trạng thái triển khai hiện tại và thông tin cho Intern B

### 11.1. Phần Intern A đã triển khai

Đã thêm mô hình `mydevice` dạng QEMU `SysBusDevice`, đăng ký cấu hình build và tích hợp thiết bị vào machine `virt` của RISC-V. QEMU đã build thành công với cấu hình hiện tại bằng `ninja -C build` (ngày 16/12/2026). Chưa chạy firmware bare-metal hoặc test chức năng MMIO end-to-end.

Thiết bị được tạo tại base address `0x10020000`, kích thước vùng MMIO `0x1000` bytes. Device Tree khai báo node `/mydevice@10020000`, `compatible = "edu,mydevice"`, `reg` tương ứng; thiết bị hiện không dùng interrupt/IRQ.

Các file triển khai trong source tree QEMU gồm:

- `hw/misc/mydevice.c`: xử lý đọc/ghi MMIO và phép cộng.
- `include/hw/misc/mydevice.h`: QOM type, register offsets, bit điều khiển/trạng thái và kích thước vùng MMIO.
- `hw/misc/Kconfig`, `hw/misc/meson.build`: khai báo và đưa thiết bị vào build.
- `hw/riscv/Kconfig`, `hw/riscv/virt.c`: bật thiết bị trên RISC-V virt, tạo thiết bị và khai báo Device Tree.

### 11.2. Register map để viết driver

| Offset | Tên | Quyền | Ý nghĩa |
|---|---|---|---|
| `0x00` | `REG_A` | Đọc/ghi | Toán hạng A, 32-bit |
| `0x04` | `REG_B` | Đọc/ghi | Toán hạng B, 32-bit |
| `0x08` | `REG_CTRL` | Đọc/ghi | Ghi bit `START` để chạy phép tính |
| `0x0C` | `REG_STATUS` | Chỉ đọc | Bit `DONE` báo phép tính hoàn tất |
| `0x10` | `REG_RESULT` | Chỉ đọc | Kết quả phép cộng 32-bit |

Các hằng số hiện có: `MYDEVICE_CTRL_START = 1 << 0`, `MYDEVICE_STATUS_DONE = 1 << 0`. Ghi `START` làm thiết bị tính đồng bộ `REG_RESULT = REG_A + REG_B` và đặt `DONE`; chưa có độ trễ/busy state, IRQ, phép trừ/nhân/chia hay báo lỗi tràn số. Phép cộng đang lưu vào `uint32_t`, vì vậy driver nên xác nhận kết quả theo modulo 2^32 nếu thử giá trị gây tràn.

Firmware nên truy cập bằng các lần đọc/ghi MMIO 32-bit little-endian tại `DEVICE_BASE + offset`. Chỉ truy cập đúng các offset trên và dùng kích thước 4 byte; truy cập sai kích thước/offset được ghi log guest error. `STATUS` và `RESULT` là read-only.

### 11.3. Việc Intern B cần tiếp tục

1. Tạo macro/driver cho base address và các offset/bit như bảng trên.
2. Viết test cơ bản: khởi tạo A/B, ghi `START`, đọc `DONE`, đọc kết quả và đối chiếu với phép cộng 32-bit.
3. Thêm ca biên: 0, số lớn, tràn unsigned 32-bit; thử đọc/ghi status/result và ghi nhận hành vi.
4. Chạy firmware trên QEMU RISC-V virt có thiết bị, lưu log PASS/FAIL và lệnh chạy chính xác.
5. Nếu muốn thay đổi register map hoặc ngữ nghĩa `START`/`DONE`, trao đổi với Intern A trước để đồng bộ device model và driver.

### 11.4. Lệnh build và chạy gợi ý

Trong bản source QEMU đã tích hợp thiết bị:

```bash
ninja -C build
build/qemu-system-riscv64 -machine virt -nographic -kernel <firmware.elf>
```

Lệnh chạy trên chỉ là mẫu; thay `<firmware.elf>` bằng firmware đã build và bổ sung tùy chọn boot phù hợp. Cần lưu lại log chạy thực tế để xác nhận thiết bị được truy cập đúng. Build thành công chỉ xác nhận mã QEMU biên dịch được, chưa thay thế kiểm thử firmware.
