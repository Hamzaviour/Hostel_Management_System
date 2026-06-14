# Hostel Management System — PDC Lab Project

**Parallel and Distributed Computing Lab**  
**University of Central Punjab (UCP) | BSAI**

A console-based **Hostel Management System** in C with role-based access (Admin & Student), fee/room/mess management, and parallel performance benchmarks using **Sequential**, **OpenMP**, and **POSIX Threads**.

---

## Authors

| Name | Roll Number |
|------|-------------|
| Ch Hamza Younas | L1F23BAI0089 |
| Muhammad Abdullah | L1F23BSAI0063 |

**Submitted to:** Ma'am Khadija

---

## Features

### Admin / Warden
- Room management (add, view, delete — duplicate room check)
- Student management (view, search, delete)
- Fee challans, payment recording (due-only), defaulter list
- Mess menu & complaint management
- **PDC Performance Test** (Sequential / OpenMP / Pthreads)

### Student
- Profile & room details
- Fee dashboard (rent, mess, utility)
- File complaints
- View mess menu
- **PDC Performance Test**

### PDC Parallel Computing
- Fee risk calculation (heavy math workload)
- Parallel student search
- Timing via `clock()` and `CLOCKS_PER_SEC`
- Speedup comparison across 1, 2, and 4 threads

---

## Project Structure

```
PDC LAB PROJECT/
├── hostel_pdc.c          # Main program (menus, logic, PDC code)
├── hostel_mock_data.c    # Mock/seed data
├── hostel_data.h         # Shared declarations
├── generate_report.py    # Word report generator (optional)
├── Screenshot/
│   ├── Admin User/       # Admin screenshots
│   └── Student/          # Student screenshots
└── README.md
```

> Data is stored using **parallel arrays** (no `struct`), as per lab requirements.

---

## Demo Logins

| Role | Credentials |
|------|-------------|
| **Admin** | `admin` / `admin123` |
| **Student** | `UCP-BSAI-1001` / `student123` |

---

## Compile & Run

### Windows (MSYS2 UCRT64 / MINGW64)

```bash
cd "PDC LAB PROJECT"
gcc -O2 -fopenmp hostel_pdc.c hostel_mock_data.c -o hostel_pdc.exe -lpthread -lm
./hostel_pdc.exe
```

### Linux / Ubuntu (Lab)

```bash
gcc -O2 -fopenmp hostel_pdc.c hostel_mock_data.c -o hostel_pdc -lpthread -lm
./hostel_pdc
```

---

## PDC Performance Results (Sample)

| Method | Time (sec) | Speedup |
|--------|------------|---------|
| Sequential (1 thread) | 0.0260 | 1.00x |
| OpenMP (2 threads) | 0.0120 | 2.17x |
| OpenMP (4 threads) | 0.0110 | 2.36x |
| Pthread (4 threads) | 0.0130 | 2.00x |

---

## Screenshots — Admin User

### Login Portal
![Login Portal](Screenshot/Admin%20User/Login.jpg)

### Admin Main Menu
![Admin Menu](Screenshot/Admin%20User/Admin%20Menu.jpg)

### Room List
![Room List](Screenshot/Admin%20User/Room%20List.jpg)

### Adding a Room
![Adding Room](Screenshot/Admin%20User/Adding%20Room.jpg)

### Room Added Successfully
![New Room Added](Screenshot/Admin%20User/New%20Room%20Added.jpg)

### Student List
![Student List](Screenshot/Admin%20User/Student%20List.jpg)

### Search Student
![Search Student](Screenshot/Admin%20User/Search%20Student.jpg)

### Fee Challans
![Fee Challans](Screenshot/Admin%20User/Fee%20Challans.jpg)

### Record Payment
![Record Payment](Screenshot/Admin%20User/Record%20Payment.jpg)

### Defaulter List
![Defaulter List](Screenshot/Admin%20User/Defaulter%20List.jpg)

### Mess Menu
![Mess Menu](Screenshot/Admin%20User/Mess%20Menu.jpg)

### Complaints
![Complaints](Screenshot/Admin%20User/Complaints.jpg)

### PDC Performance Test (Admin)
![PDC Performance Test](Screenshot/Admin%20User/Performance%20Test%20Sequential,%20Thread,%20OpenMP.jpg)

---

## Screenshots — Student User

### Student Login & Menu
![Student Menu](Screenshot/Student/Student%20Menu.jpg)

### Student Profile
![Student Profile](Screenshot/Student/Student%20Profile.jpg)

### Fee Dashboard
![Fees Check](Screenshot/Student/Fees%20Check.jpg)

### File Complaint
![File Complaint](Screenshot/Student/File%20Complaint.jpg)

### Mess Menu Viewer
![Mess Menu](Screenshot/Student/Mess%20Memu.jpg)

### PDC Performance Test (Student)
![Student PDC Performance](Screenshot/Student/Student%20PDC%20Performance.jpg)

---

## Technologies Used

- **Language:** C (GCC)
- **Parallel:** OpenMP (`-fopenmp`), POSIX Threads (`-lpthread`)
- **Math:** libm (`sin`, `cos` for benchmark workload)
- **Timing:** `time.h` — `clock()`, `CLOCKS_PER_SEC`

---

## License

This project was developed for **UCP PDC Lab** coursework. Free to use for educational purposes.

---

## Acknowledgments

- University of Central Punjab — Faculty of Information Technology
- Course Instructor: Ma'am Khadija
- Parallel and Distributed Computing Lab
