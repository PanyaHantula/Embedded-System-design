# Embedded System Design — Example Code

ตัวอย่างโค้ดประกอบวิชาการออกแบบระบบสมองกลฝังตัว (ESP32 + PlatformIO)

## โครงสร้าง Repository

```
Example Code/                        ← root ของ git repository
├── README.md
├── ESP32_CYD_TFT_installation_Guide/
├── week02-ESP32-LVGL_Testing/
└── week03-.../                      ← โปรเจกต์สัปดาห์ถัดไปวางระดับเดียวกัน
```

แต่ละสัปดาห์เป็นโปรเจกต์ PlatformIO แยกโฟลเดอร์ ทุกโฟลเดอร์อยู่ใน repository เดียวกัน

---

## คำสั่ง Git ที่ใช้ประจำ

### Push งานที่แก้ไขขึ้น GitHub

รันจากในโฟลเดอร์ `Example Code` หรือโฟลเดอร์ย่อยใดก็ได้

```bash
git pull                          # 1. ดึงงานล่าสุดจาก GitHub ก่อน
git status                        # 2. ดูว่าไฟล์ไหนเปลี่ยน
git add .                         # 3. เลือกไฟล์ที่เปลี่ยน (ภายในโฟลเดอร์ที่ยืนอยู่)
git commit -m "อธิบายสิ่งที่แก้"     #    บันทึกเป็น commit
git push                          # 4. ส่งขึ้น GitHub
```

### ดึงงานล่าสุดจาก GitHub

```bash
git pull
```

### เพิ่มโปรเจกต์สัปดาห์ใหม่ (เช่น week03)

1. สร้างโปรเจกต์ PlatformIO ไว้ในโฟลเดอร์ `Example Code`
2. ตรวจว่าในโฟลเดอร์โปรเจกต์มีไฟล์ `.gitignore` ที่มีบรรทัด `.pio`
3. รันคำสั่ง

```bash
cd "Example Code"
git pull
git add week03-...                # ใส่ชื่อโฟลเดอร์จริง
git status                        # ตรวจรายการไฟล์ ต้องไม่มี .pio/
git commit -m "Add week03 ... project"
git push
```

> **ห้าม** `git init` ในโฟลเดอร์สัปดาห์ใหม่ เพราะจะกลายเป็น repository แยก

### คำสั่งตรวจสอบ

```bash
git status                        # ไฟล์ที่เปลี่ยน / ยังไม่ commit
git log --oneline -10             # ประวัติ commit ล่าสุด 10 รายการ
git diff                          # ดูรายละเอียดสิ่งที่แก้ (ยังไม่ add)
git remote -v                     # ดู URL ของ GitHub ที่เชื่อมอยู่
```

### ยกเลิก / แก้ไข

```bash
git reset <ไฟล์หรือโฟลเดอร์>         # เอาออกจากรายการที่ add ไว้ (ไฟล์ไม่หาย)
git restore <ไฟล์>                 # ทิ้งการแก้ไขในไฟล์ กลับเป็นแบบ commit ล่าสุด (ย้อนไม่ได้)
git commit --amend -m "ข้อความใหม่"  # แก้ข้อความ commit ล่าสุด (ก่อน push เท่านั้น)
```

---

## ปัญหาที่พบบ่อย

| อาการ | สาเหตุ | วิธีแก้ |
|---|---|---|
| `git push` ขึ้น `rejected` | บน GitHub มีงานใหม่ที่ในเครื่องยังไม่มี | `git pull` แล้ว `git push` ใหม่ |
| `git pull` ขึ้น `CONFLICT` | ไฟล์เดียวกันถูกแก้ทั้งในเครื่องและบน GitHub | เปิดไฟล์ที่ชน แก้ส่วนที่มี `<<<<<<<` / `>>>>>>>` แล้ว `git add` + `git commit` |
| `git status` เห็นไฟล์ใน `.pio/` | `.gitignore` ของโปรเจกต์ไม่มี `.pio` | เพิ่ม `.pio` ลงใน `.gitignore` แล้ว `git reset .pio` |
| `fatal: not a git repository` | ยืนอยู่นอกโฟลเดอร์ `Example Code` | `cd` เข้าไปใน `Example Code` ก่อน |

---

## การตั้งค่าครั้งแรก (บันทึกไว้อ้างอิง ทำแล้ว ไม่ต้องทำซ้ำ)

```bash
cd "Example Code"
git init
git remote add origin https://github.com/PanyaHantula/Embedded-System-design.git
printf '/backup/\n/Manual and Config/\n.DS_Store\n' >> .git/info/exclude
git fetch origin
git checkout -b main --track origin/main
```

ถ้าจะใช้งานบนเครื่องอื่น ให้ clone แทน

```bash
git clone https://github.com/PanyaHantula/Embedded-System-design.git
```
