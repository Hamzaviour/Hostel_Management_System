/*
 * HOSTEL MANAGEMENT SYSTEM - PDC LAB PROJECT
 * Made by: Ch Hamza Younas & Abdullah
 *
 * Compile:
 *   gcc -O2 -fopenmp -lpthread hostel_pdc.c hostel_mock_data.c -o hostel_pdc -lm
 *
 * Run:
 *   ./hostel_pdc
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <pthread.h>
#include <omp.h>
#include "hostel_data.h"

#define WORK 80000
#define THREADS 4

int   pdc_idx[MAX_STUDENTS];
float pdc_val[MAX_STUDENTS];

int thread_start[THREADS];
int thread_end[THREADS];

/* -------- UI helpers -------- */
#define BOX_W 62

void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void print_line(char ch, int n) {
    int i;
    for (i = 0; i < n; i++) putchar(ch);
    putchar('\n');
}

void show_header() {
    clear_screen();
    print_line('=', BOX_W);
    printf("          HOSTEL MANAGEMENT SYSTEM\n");
    printf("          PDC LAB PROJECT | UCP BSAI\n");
    printf("       Ch Hamza Younas & Abdullah\n");
    print_line('=', BOX_W);
}

void show_box_line() {
    int i;
    printf("  +");
    for (i = 0; i < BOX_W - 4; i++) putchar('-');
    printf("+\n");
}

void show_box_top()    { show_box_line(); }
void show_box_mid()    { show_box_line(); }
void show_box_bottom() { show_box_line(); }

void show_page(char *title) {
    show_header();
    printf("\n");
    show_box_top();
    printf("  |  %-56s  |\n", title);
    show_box_bottom();
}

void show_title(char *title) {
    printf("\n");
    print_line('-', BOX_W);
    printf("  >> %s\n", title);
    print_line('-', BOX_W);
}

void table_sep() {
    show_box_line();
}

void show_success(char *msg) {
    printf("\n");
    show_box_top();
    printf("  |  [ OK ]  %-48s  |\n", msg);
    show_box_bottom();
}

void show_error(char *msg) {
    printf("\n");
    show_box_top();
    printf("  |  [ !! ]  %-48s  |\n", msg);
    show_box_bottom();
}

void show_info(char *msg) {
    printf("\n");
    show_box_top();
    printf("  |  [ i ]  %-49s  |\n", msg);
    show_box_bottom();
}

void input_label(char *label) {
    printf("  >> %s ", label);
}

void pause_screen() {
    printf("\n  >> Press ENTER to continue...");
    getchar();
}

const char *pay_tag(int paid) {
    return paid ? " PAID " : " DUE  ";
}

const char *complaint_tag(int st) {
    if (st == 1) return "IN PROGRESS";
    if (st == 2) return " RESOLVED ";
    return "  PENDING  ";
}

const char *room_tag(int occ, int cap) {
    if (occ == 0) return " VACANT  ";
    if (occ < cap) return " PARTIAL ";
    return "   FULL  ";
}

void show_welcome() {
    show_header();
    printf("\n");
    show_box_top();
    printf("  |              WELCOME TO HOSTEL MS                       |\n");
    printf("  |     Rooms . Fees . Mess . Complaints . PDC Lab           |\n");
    show_box_mid();
    printf("  |  DEMO ACCOUNTS                                           |\n");
    printf("  |    Admin   : admin / admin123                            |\n");
    printf("  |    Student : UCP-BSAI-1001 / student123                  |\n");
    show_box_mid();
    printf("  |  Loaded : %2d rooms  |  %2d students                      |\n",
           room_count, student_count);
    show_box_bottom();
}

void show_login_portal() {
    show_header();
    printf("\n");
    show_box_top();
    printf("  |                    LOGIN PORTAL                          |\n");
    show_box_mid();
    printf("  |   [1]  Admin / Warden Login                              |\n");
    printf("  |   [2]  Student Login                                     |\n");
    printf("  |   [0]  Exit Program                                      |\n");
    show_box_bottom();
    printf("\n  >> Enter choice : ");
}

void show_admin_login_form() {
    show_page("ADMIN / WARDEN LOGIN");
    printf("\n");
    show_box_top();
    printf("  |  Enter your credentials below                            |\n");
    show_box_bottom();
    printf("\n");
}

void show_student_login_form() {
    show_page("STUDENT LOGIN");
    printf("\n");
    show_box_top();
    printf("  |  Enter roll number and password                          |\n");
    show_box_bottom();
    printf("\n");
}

void show_admin_menu_screen() {
    show_header();
    printf("\n");
    show_box_top();
    printf("  |           ADMIN CONTROL CENTER - MAIN MENU               |\n");
    show_box_mid();
    printf("  |  ROOMS & STUDENTS       |  FEES & OPERATIONS             |\n");
    printf("  |   1. View Rooms         |   7. Fee Challans              |\n");
    printf("  |   2. Add Room           |   8. Record Payment            |\n");
    printf("  |   3. Delete Room        |   9. Defaulter List            |\n");
    printf("  |   4. View Students      |  10. Mess Menu                 |\n");
    printf("  |   5. Delete Student     |  11. Complaints                |\n");
    printf("  |   6. Search Student     |                                |\n");
    show_box_mid();
    printf("  |  PDC LAB  :  12. Performance Test                         |\n");
    show_box_mid();
    printf("  |   0. Logout                                              |\n");
    show_box_bottom();
    printf("\n  >> Enter choice : ");
}

void show_student_menu_screen() {
    char disp[44];
    show_header();
    strncpy(disp, s_name[current_student_idx], 43);
    disp[43] = '\0';
    printf("\n");
    show_box_top();
    printf("  |           STUDENT SELF-SERVICE PORTAL                    |\n");
    show_box_mid();
    printf("  |  Logged in : %-44s |\n", disp);
    show_box_mid();
    printf("  |   1. My Profile & Room Details                           |\n");
    printf("  |   2. My Fees & Payment Status                            |\n");
    printf("  |   3. File a Complaint                                    |\n");
    printf("  |   4. View Mess Menu                                      |\n");
    printf("  |   5. PDC Performance Test                                |\n");
    show_box_mid();
    printf("  |   0. Logout                                              |\n");
    show_box_bottom();
    printf("\n  >> Enter choice : ");
}

void show_login_success(char *role, char *name) {
    char line[50];
    printf("\n");
    show_box_top();
    if (name != NULL) {
        sprintf(line, "Welcome %s! (%s)", name, role);
        printf("  |  LOGIN SUCCESS  |  %-37s  |\n", line);
    } else {
        printf("  |  LOGIN SUCCESS  |  %-37s  |\n", role);
    }
    show_box_bottom();
}

void show_login_fail(char *msg) {
    printf("\n");
    show_box_top();
    printf("  |  LOGIN FAILED   |  %-37s  |\n", msg);
    show_box_bottom();
}

/* find student by roll number */
int find_student(char roll[]) {
    int i;
    for (i = 0; i < student_count; i++) {
        if (s_active[i] == 1 && strcmp(s_roll[i], roll) == 0)
            return i;
    }
    return -1;
}

/* check if student name/roll matches keyword */
int match_student(int i, char key[]) {
    if (s_active[i] == 0) return 0;
    if (strstr(s_name[i], key) != NULL) return 1;
    if (strstr(s_roll[i], key) != NULL) return 1;
    return 0;
}

/* get today's date string */
void get_today(char *buf) {
    time_t t = time(NULL);
    strftime(buf, 20, "%Y-%m-%d", localtime(&t));
}
/* find room by room number */
int find_room(char num[]) {
    int i;
    for (i = 0; i < room_count; i++) {
        if (r_active[i] == 1 && strcmp(r_number[i], num) == 0)
            return i;
    }
    return -1;
}

/* login screen */
int do_login() {
    int choice;
    char user[40], pass[40], roll[20];

    show_login_portal();
    if (scanf("%d", &choice) != 1) {
        getchar();
        show_login_fail("Invalid input");
        pause_screen();
        return -1;
    }
    getchar();

    if (choice == 0) return 0;

    if (choice == 1) {
        show_admin_login_form();
        input_label("Username : ");
        fgets(user, 40, stdin);
        user[strlen(user) - 1] = '\0';
        input_label("Password : ");
        fgets(pass, 40, stdin);
        pass[strlen(pass) - 1] = '\0';
        if (strcmp(user, "admin") == 0 && strcmp(pass, "admin123") == 0) {
            current_user_role = 1;
            show_login_success("ADMIN", "Warden");
            pause_screen();
            return 1;
        }
        show_login_fail("Wrong username or password");
        pause_screen();
        return -1;
    }

    if (choice == 2) {
        show_student_login_form();
        input_label("Roll No  : ");
        fgets(roll, 20, stdin);
        roll[strlen(roll) - 1] = '\0';
        input_label("Password : ");
        fgets(pass, 40, stdin);
        pass[strlen(pass) - 1] = '\0';
        current_student_idx = find_student(roll);
        if (current_student_idx >= 0 && strcmp(s_password[current_student_idx], pass) == 0) {
            current_user_role = 2;
            show_login_success("STUDENT", s_name[current_student_idx]);
            pause_screen();
            return 1;
        }
        show_login_fail("Wrong roll no or password");
        pause_screen();
        return -1;
    }

    show_login_fail("Invalid option selected");
    pause_screen();
    return -1;
}

/* admin - view all rooms */
void view_rooms() {
    int i, count = 0;
    show_page("ROOM LIST");
    table_sep();
    printf("  | ID | Room   | Floor | Type      | AC | Occ/Cap | Status  | Rent     |\n");
    table_sep();
    for (i = 0; i < room_count; i++) {
        if (r_active[i] == 0) continue;
        printf("  | %-2d | %-6s | %-5d | %-9s | %-2s | %d/%-3d  | %s | %8.0f |\n",
               r_id[i], r_number[i], r_floor[i], r_type[i],
               r_ac[i] ? "Y" : "N", r_occupied[i], r_capacity[i],
               room_tag(r_occupied[i], r_capacity[i]), r_rent[i]);
        count++;
    }
    table_sep();
    show_info("Total active rooms listed above.");
    printf("  Count: %d room(s)\n", count);
}

/* admin - add room */
void add_room() {
    int i;
    char num[10];

    if (room_count >= MAX_ROOMS) {
        show_page("ADD ROOM");
        show_error("Room list is full!");
        return;
    }
    show_page("ADD ROOM");
    show_box_top();
    printf("  |  Fill in the details for the new room                     |\n");
    show_box_bottom();
    printf("\n");
    input_label("Room No (R-101) : ");
    fgets(num, 10, stdin);
    num[strlen(num) - 1] = '\0';

    if (find_room(num) >= 0) {
        show_error("Room already exists! Duplicate not allowed.");
        return;
    }

    i = room_count;
    r_id[i] = i + 1;
    r_active[i] = 1;
    strcpy(r_number[i], num);
    input_label("Floor           : ");
    scanf("%d", &r_floor[i]);
    getchar();
    input_label("Type (2/4 seat) : ");
    fgets(r_type[i], 20, stdin);
    r_type[i][strlen(r_type[i]) - 1] = '\0';
    input_label("AC (1=Yes 0=No) : ");
    scanf("%d", &r_ac[i]);
    input_label("Capacity        : ");
    scanf("%d", &r_capacity[i]);
    input_label("Monthly Rent    : ");
    scanf("%f", &r_rent[i]);
    getchar();
    r_occupied[i] = 0;
    r_beds[i] = r_capacity[i];
    r_chairs[i] = r_capacity[i];
    r_fans[i] = 2;
    r_tables[i] = 1;
    room_count++;
    show_success("Room added successfully!");
    printf("  Room %s | Floor %d | Rent PKR %.0f\n", num, r_floor[i], r_rent[i]);
}

/* admin - delete room */
void delete_room() {
    char num[10];
    int ri, i, students_in_room = 0;

    show_page("DELETE ROOM");
    input_label("Room No to delete : ");
    fgets(num, 10, stdin);
    num[strlen(num) - 1] = '\0';

    ri = find_room(num);
    if (ri < 0) {
        show_error("Room not found!");
        return;
    }

    for (i = 0; i < student_count; i++) {
        if (s_active[i] == 1 && s_room_id[i] == ri + 1)
            students_in_room++;
    }

    if (students_in_room > 0) {
        show_error("Cannot delete - students still assigned!");
        printf("  %d student(s) in room %s\n", students_in_room, num);
        return;
    }

    r_active[ri] = 0;
    show_success("Room deleted successfully!");
    printf("  Removed: %s\n", num);
}

/* admin - view students */
void view_students() {
    int i, count = 0;
    show_page("STUDENT LIST");
    table_sep();
    printf("  | ID | Name              | Roll         | Room  | Rent | Mess | Status |\n");
    table_sep();
    for (i = 0; i < student_count; i++) {
        if (s_active[i] == 0) continue;
        if (s_room_id[i] > 0) {
            printf("  | %-2d | %-17s | %-12s | %-5s | %s | %s | %-6s |\n",
                   s_id[i], s_name[i], s_roll[i], r_number[s_room_id[i] - 1],
                   pay_tag(s_rent_paid[i]), pay_tag(s_mess_paid[i]),
                   (s_rent_paid[i] && s_mess_paid[i]) ? "CLEAR" : " DUE  ");
        } else {
            printf("  | %-2d | %-17s | %-12s | %-5s | %s | %s | %-6s |\n",
                   s_id[i], s_name[i], s_roll[i], "None",
                   pay_tag(s_rent_paid[i]), pay_tag(s_mess_paid[i]),
                   (s_rent_paid[i] && s_mess_paid[i]) ? "CLEAR" : " DUE  ");
        }
        count++;
    }
    table_sep();
    printf("  Total active students: %d\n", count);
}

/* admin - delete student */
void delete_student() {
    char roll[20];
    int idx, ri, confirm;

    show_page("DELETE STUDENT");
    input_label("Roll No to delete : ");
    fgets(roll, 20, stdin);
    roll[strlen(roll) - 1] = '\0';

    idx = find_student(roll);
    if (idx < 0) {
        show_error("Student not found!");
        return;
    }

    show_box_top();
    printf("  |  Student : %-44s |\n", s_name[idx]);
    printf("  |  Roll    : %-44s |\n", s_roll[idx]);
    show_box_bottom();
    input_label("Confirm delete (1=Yes 0=No) : ");
    if (scanf("%d", &confirm) != 1 || confirm != 1) {
        getchar();
        show_info("Delete cancelled.");
        return;
    }
    getchar();

    if (s_room_id[idx] > 0) {
        ri = s_room_id[idx] - 1;
        if (ri >= 0 && ri < room_count && r_occupied[ri] > 0)
            r_occupied[ri]--;
    }
    s_active[idx] = 0;
    s_room_id[idx] = 0;
    show_success("Student record deleted.");
    printf("  Removed: %s (%s)\n", s_name[idx], s_roll[idx]);
}

/* admin - search student */
void search_student() {
    char key[30];
    clock_t start, end;
    double search_t, search_ticks;
    int i, found = 0;

    show_page("SEARCH STUDENT");
    input_label("Enter roll or name : ");
    fgets(key, 30, stdin);
    key[strlen(key) - 1] = '\0';

    table_sep();
    printf("  | Name              | Roll         | Room  | Rent | Mess |\n");
    table_sep();

    start = clock();
    for (i = 0; i < student_count; i++) {
        if (match_student(i, key)) {
            if (s_room_id[i] > 0)
                printf("  | %-17s | %-12s | %-5s | %s | %s |\n",
                       s_name[i], s_roll[i], r_number[s_room_id[i] - 1],
                       pay_tag(s_rent_paid[i]), pay_tag(s_mess_paid[i]));
            else
                printf("  | %-17s | %-12s | %-5s | %s | %s |\n",
                       s_name[i], s_roll[i], "None",
                       pay_tag(s_rent_paid[i]), pay_tag(s_mess_paid[i]));
            found++;
        }
    }
    end = clock();
    search_ticks = (double)(end - start);
    search_t = search_ticks / CLOCKS_PER_SEC;

    table_sep();
    if (found == 0)
        show_error("No matching student found.");
    else
        show_info("Search completed.");
    printf("  Found     : %d student(s)\n", found);
    printf("  Time      : %.6f sec\n", search_t);
    printf("  CPU Ticks : %ld\n", (long)search_ticks);
}

/* admin - record payment */
void record_payment() {
    char roll[20], date[20];
    int idx, ch, rent_due = 0, mess_due = 0;

    show_page("RECORD PAYMENT");
    input_label("Roll No : ");
    fgets(roll, 20, stdin);
    roll[strlen(roll) - 1] = '\0';
    idx = find_student(roll);
    if (idx < 0) {
        show_error("Student not found!");
        return;
    }

    rent_due = (s_rent_paid[idx] == 0) ? 1 : 0;
    mess_due = (s_mess_paid[idx] == 0) ? 1 : 0;

    show_box_top();
    printf("  |  Student : %-44s |\n", s_name[idx]);
    printf("  |  Roll    : %-44s |\n", s_roll[idx]);
    show_box_bottom();

    if (rent_due == 0 && mess_due == 0) {
        show_success("All payments CLEAR - nothing to record.");
        printf("  Rent : PAID  |  Mess : PAID\n");
        printf("  Last payment : %s\n", s_last_pay_date[idx]);
        return;
    }

    printf("\n  Pending Dues:\n");
    table_sep();
    if (rent_due) printf("  |  [1] Room Rent  : PKR %-35.0f |\n", s_rent_due[idx]);
    else           printf("  |  Room Rent     : ALREADY PAID                        |\n");
    if (mess_due) printf("  |  [2] Mess Fee   : PKR %-35.0f |\n", s_mess_due[idx]);
    else           printf("  |  Mess Fee      : ALREADY PAID                        |\n");
    table_sep();

    if (rent_due && mess_due)
        input_label("Pay (1=Rent 2=Mess 3=Both) : ");
    else if (rent_due)
        input_label("Pay (1=Record Rent) : ");
    else
        input_label("Pay (2=Record Mess) : ");

    if (scanf("%d", &ch) != 1) {
        getchar();
        show_error("Invalid input.");
        return;
    }
    getchar();

    if (ch == 1 && rent_due == 0) {
        show_error("Rent already clear.");
        return;
    }
    if (ch == 2 && mess_due == 0) {
        show_error("Mess fee already clear.");
        return;
    }

    get_today(date);
    if ((ch == 1 || ch == 3) && rent_due) s_rent_paid[idx] = 1;
    if ((ch == 2 || ch == 3) && mess_due) s_mess_paid[idx] = 1;
    strcpy(s_last_pay_date[idx], date);

    show_success("Payment recorded successfully!");
    printf("  Date   : %s\n", date);
    printf("  Rent   : %s  |  Mess : %s\n",
           pay_tag(s_rent_paid[idx]), pay_tag(s_mess_paid[idx]));
    if (s_rent_paid[idx] && s_mess_paid[idx])
        printf("  Status : ALL CLEAR (updated in student list)\n");
}

/* admin - defaulter list */
void show_defaulters() {
    int i, count = 0;
    show_page("DEFAULTER LIST");
    table_sep();
    printf("  | Name              | Roll         | Rent | Mess |\n");
    table_sep();
    for (i = 0; i < student_count; i++) {
        if (s_active[i] == 1 && (s_rent_paid[i] == 0 || s_mess_paid[i] == 0)) {
            printf("  | %-17s | %-12s | %s | %s |\n",
                   s_name[i], s_roll[i],
                   pay_tag(s_rent_paid[i]), pay_tag(s_mess_paid[i]));
            count++;
        }
    }
    table_sep();
    if (count == 0)
        show_success("No defaulters - all fees clear!");
    else
        printf("  Total defaulters: %d\n", count);
}

/* admin - fee challan */
void show_challans() {
    int i;
    float total, grand = 0;
    show_page("FEE CHALLANS");
    table_sep();
    printf("  | Name              | Rent     | Mess    | Utility | Total    |\n");
    table_sep();
    for (i = 0; i < student_count; i++) {
        if (s_active[i] == 0) continue;
        total = s_rent_due[i] + s_mess_due[i] + s_utility_due[i];
        printf("  | %-17s | %8.0f | %7.0f | %7.0f | %8.0f |\n",
               s_name[i], s_rent_due[i], s_mess_due[i], s_utility_due[i], total);
        grand += total;
    }
    table_sep();
    printf("  Grand Total Monthly Dues : PKR %.0f\n", grand);
}

/* admin - mess menu */
void show_mess_admin() {
    int d;
    const char *days[] = {"Mon","Tue","Wed","Thu","Fri","Sat","Sun"};
    show_page("WEEKLY MESS MENU");
    for (d = 0; d < 7; d++) {
        show_box_top();
        printf("  |  DAY %d - %-5s                                           |\n", d + 1, days[d]);
        printf("  |  Breakfast : %-42s |\n", mess_menu[d][0]);
        printf("  |  Lunch     : %-42s |\n", mess_menu[d][1]);
        printf("  |  Dinner    : %-42s |\n", mess_menu[d][2]);
        show_box_bottom();
    }
}

/* admin - complaints */
void show_complaints_admin() {
    int i;
    show_page("COMPLAINT MANAGEMENT");
    if (complaint_count == 0) {
        show_info("No complaints in the system.");
        return;
    }
    table_sep();
    printf("  | ID | Status      | Complaint                              |\n");
    table_sep();
    for (i = 0; i < complaint_count; i++) {
        printf("  | %-2d | %s | %-38s |\n",
               c_id[i], complaint_tag(c_status[i]), c_text[i]);
    }
    table_sep();
}

/* admin menu */
void admin_menu() {
    int ch;
    do {
        show_admin_menu_screen();
        if (scanf("%d", &ch) != 1) {
            getchar();
            printf("\n  Invalid choice. Try again.\n");
            pause_screen();
            continue;
        }
        getchar();

        if (ch == 1) view_rooms();
        else if (ch == 2) add_room();
        else if (ch == 3) delete_room();
        else if (ch == 4) view_students();
        else if (ch == 5) delete_student();
        else if (ch == 6) search_student();
        else if (ch == 7) show_challans();
        else if (ch == 8) record_payment();
        else if (ch == 9) show_defaulters();
        else if (ch == 10) show_mess_admin();
        else if (ch == 11) show_complaints_admin();
        else if (ch == 12) pdc_test();
        else if (ch == 0) {
            current_user_role = 0;
            show_info("Admin logged out successfully.");
        } else {
            show_error("Invalid choice. Try again.");
        }

        if (ch != 0) pause_screen();
    } while (ch != 0);
}

/* student - profile */
void student_profile() {
    int idx = current_student_idx;
    int ri;
    show_page("MY PROFILE");
    show_box_top();
    printf("  |  PERSONAL DETAILS                                          |\n");
    printf("  |  Name  : %-47s |\n", s_name[idx]);
    printf("  |  Roll  : %-47s |\n", s_roll[idx]);
    printf("  |  Phone : %-47s |\n", s_phone[idx]);
    show_box_mid();
    if (s_room_id[idx] > 0) {
        ri = s_room_id[idx] - 1;
        printf("  |  ROOM DETAILS                                              |\n");
        printf("  |  Room  : %-47s |\n", r_number[ri]);
        printf("  |  Floor : %-47d |\n", r_floor[ri]);
        printf("  |  Type  : %-47s |\n", r_type[ri]);
        printf("  |  AC    : %-47s |\n", r_ac[ri] ? "Yes" : "No");
    } else {
        printf("  |  Room  : Not assigned yet                                  |\n");
    }
    show_box_bottom();
}

/* student - fees */
void student_fees() {
    int idx = current_student_idx;
    float total;
    show_page("MY FEES DASHBOARD");
    table_sep();
    printf("  | Fee Type  | Amount (PKR) | Status  |\n");
    table_sep();
    printf("  | Room Rent | %12.0f | %s |\n", s_rent_due[idx], pay_tag(s_rent_paid[idx]));
    printf("  | Mess Fee  | %12.0f | %s |\n", s_mess_due[idx], pay_tag(s_mess_paid[idx]));
    printf("  | Utility   | %12.0f |   N/A   |\n", s_utility_due[idx]);
    total = s_rent_due[idx] + s_mess_due[idx] + s_utility_due[idx];
    table_sep();
    printf("  | TOTAL     | %12.0f |         |\n", total);
    table_sep();
    if (s_rent_paid[idx] && s_mess_paid[idx])
        show_success("ALL PAYMENTS CLEAR");
    else
        show_error("PENDING DUES - visit warden office");
}

/* student - add complaint */
void student_complaint() {
    int idx = current_student_idx;
    show_page("FILE COMPLAINT");
    if (complaint_count >= MAX_COMPLAINTS) {
        show_error("Complaint queue is full!");
        return;
    }
    show_box_top();
    printf("  |  Describe issue (Wi-Fi, plumbing, electricity...)        |\n");
    show_box_bottom();
    printf("\n  >> Complaint : ");
    fgets(c_text[complaint_count], MAX_TEXT, stdin);
    c_text[complaint_count][strlen(c_text[complaint_count]) - 1] = '\0';
    c_id[complaint_count] = complaint_count + 1;
    c_student_idx[complaint_count] = idx;
    c_status[complaint_count] = 0;
    complaint_count++;
    show_success("Complaint submitted!");
    printf("  Ticket #%d | Status : PENDING\n", c_id[complaint_count - 1]);
}

/* student - mess menu */
void student_mess() {
    int d;
    const char *days[] = {"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
    show_page("MESS MENU");
    for (d = 0; d < 7; d++) {
        show_box_top();
        printf("  |  %-10s                                                 |\n", days[d]);
        printf("  |  Breakfast : %-42s |\n", mess_menu[d][0]);
        printf("  |  Lunch     : %-42s |\n", mess_menu[d][1]);
        printf("  |  Dinner    : %-42s |\n", mess_menu[d][2]);
        show_box_bottom();
    }
}

/* student menu */
void student_menu() {
    int ch;
    do {
        show_student_menu_screen();
        if (scanf("%d", &ch) != 1) {
            getchar();
            printf("\n  Invalid choice. Try again.\n");
            pause_screen();
            continue;
        }
        getchar();

        if (ch == 1) student_profile();
        else if (ch == 2) student_fees();
        else if (ch == 3) student_complaint();
        else if (ch == 4) student_mess();
        else if (ch == 5) pdc_test();
        else if (ch == 0) {
            current_user_role = 0;
            show_info("Student logged out successfully.");
        } else {
            show_error("Invalid choice. Try again.");
        }

        if (ch != 0) pause_screen();
    } while (ch != 0);
}

/* heavy work for PDC fee test */
float calc_score(int i) {
    double sum = 0;
    int w;
    float rent = s_rent_due[i];
    float mess = s_mess_due[i];
    for (w = 0; w < WORK; w++)
        sum = sum + sin(rent * w * 0.0001) + cos(mess + w * 0.001);
    if (s_rent_paid[i] == 0) sum = sum + 5000;
    if (s_mess_paid[i] == 0) sum = sum + 3000;
    return (float)sum;
}

/* sequential fee calculation */
double fee_serial(double *ticks) {
    clock_t start, end;
    int i;
    start = clock();
    for (i = 0; i < student_count; i++) {
        pdc_idx[i] = i;
        pdc_val[i] = calc_score(i);
    }
    end = clock();
    *ticks = (double)(end - start);
    return *ticks / CLOCKS_PER_SEC;
}

/* sequential student search */
int search_serial(char key[], double *ticks) {
    clock_t start, end;
    int i, found = 0;
    start = clock();
    for (i = 0; i < student_count; i++) {
        if (match_student(i, key))
            found++;
    }
    end = clock();
    *ticks = (double)(end - start);
    return found;
}

/* openmp fee calculation */
double fee_openmp(int n, double *ticks) {
    clock_t start, end;
    int i;
    omp_set_num_threads(n);
    start = clock();
    #pragma omp parallel for
    for (i = 0; i < student_count; i++) {
        pdc_idx[i] = i;
        pdc_val[i] = calc_score(i);
    }
    end = clock();
    *ticks = (double)(end - start);
    return *ticks / CLOCKS_PER_SEC;
}

/* openmp student search */
int search_openmp(char key[], int n, double *ticks) {
    clock_t start, end;
    int i, found = 0;
    omp_set_num_threads(n);
    start = clock();
    #pragma omp parallel for reduction(+:found)
    for (i = 0; i < student_count; i++) {
        if (match_student(i, key))
            found++;
    }
    end = clock();
    *ticks = (double)(end - start);
    return found;
}

char   search_key_global[30];
int    search_found_global = 0;
int    search_local[THREADS];
double search_ticks_global = 0;

/* pthread fee worker */
void *thread_fee_work(void *arg) {
    int t = (int)(size_t)arg;
    int i;
    for (i = thread_start[t]; i < thread_end[t]; i++) {
        pdc_idx[i] = i;
        pdc_val[i] = calc_score(i);
    }
    return NULL;
}

/* pthread search worker */
void *thread_search_work(void *arg) {
    int t = (int)(size_t)arg;
    int i;
    search_local[t] = 0;
    for (i = thread_start[t]; i < thread_end[t]; i++) {
        if (match_student(i, search_key_global))
            search_local[t]++;
    }
    return NULL;
}

/* pthread fee calculation */
double fee_pthread(int n, double *ticks) {
    clock_t start, end;
    pthread_t th[THREADS];
    int t, chunk;
    chunk = student_count / n;
    if (chunk < 1) chunk = 1;
    start = clock();
    for (t = 0; t < n; t++) {
        thread_start[t] = t * chunk;
        thread_end[t] = (t == n - 1) ? student_count : (t + 1) * chunk;
        pthread_create(&th[t], NULL, thread_fee_work, (void *)(size_t)t);
    }
    for (t = 0; t < n; t++)
        pthread_join(th[t], NULL);
    end = clock();
    *ticks = (double)(end - start);
    return *ticks / CLOCKS_PER_SEC;
}

/* pthread student search */
int search_pthread(char key[], int n, double *ticks) {
    clock_t start, end;
    pthread_t th[THREADS];
    int t, chunk;
    chunk = student_count / n;
    if (chunk < 1) chunk = 1;
    strcpy(search_key_global, key);
    search_found_global = 0;
    for (t = 0; t < n; t++)
        search_local[t] = 0;
    start = clock();
    for (t = 0; t < n; t++) {
        thread_start[t] = t * chunk;
        thread_end[t] = (t == n - 1) ? student_count : (t + 1) * chunk;
        pthread_create(&th[t], NULL, thread_search_work, (void *)(size_t)t);
    }
    for (t = 0; t < n; t++) {
        pthread_join(th[t], NULL);
        search_found_global = search_found_global + search_local[t];
    }
    end = clock();
    *ticks = (double)(end - start);
    return search_found_global;
}

/* PDC performance test */
void pdc_test() {
    char key[] = "Ali";
    double fee_t, search_t, total_t, base_total;
    double fee_ticks, search_ticks;
    int found;
    int active = 0, i;

    for (i = 0; i < student_count; i++)
        if (s_active[i]) active++;

    show_page("PDC PERFORMANCE TEST");
    show_box_top();
    printf("  |  Students in system : %-34d |\n", student_count);
    printf("  |  Active students    : %-34d |\n", active);
    printf("  |  Search keyword     : \"%-32s\" |\n", key);
    printf("  |  CLOCKS_PER_SEC     : %-34ld |\n", (long)CLOCKS_PER_SEC);
    show_box_bottom();

    printf("\n  Running parallel benchmarks...\n\n");

    printf("  [1/4] Sequential (1 thread)...\n");
    fee_t = fee_serial(&fee_ticks);
    found = search_serial(key, &search_ticks);
    search_t = search_ticks / CLOCKS_PER_SEC;
    total_t = fee_t + search_t;
    base_total = total_t;

    printf("  [2/4] OpenMP (2 threads)...\n");
    {
        double s_fee_t = fee_t, s_search_t = search_t, s_total_t = total_t;
        double s_fee_ticks = fee_ticks, s_search_ticks = search_ticks;
        int s_found = found;

        double omp2_fee_t, omp2_search_t, omp2_total_t;
        double omp2_fee_ticks, omp2_search_ticks;
        int omp2_found;

        double omp4_fee_t, omp4_search_t, omp4_total_t;
        double omp4_fee_ticks, omp4_search_ticks;
        int omp4_found;

        double pt_fee_t, pt_search_t, pt_total_t;
        double pt_fee_ticks, pt_search_ticks;
        int pt_found;

        omp2_fee_t = fee_openmp(2, &omp2_fee_ticks);
        omp2_found = search_openmp(key, 2, &omp2_search_ticks);
        omp2_search_t = omp2_search_ticks / CLOCKS_PER_SEC;
        omp2_total_t = omp2_fee_t + omp2_search_t;

        printf("  [3/4] OpenMP (4 threads)...\n");
        omp4_fee_t = fee_openmp(4, &omp4_fee_ticks);
        omp4_found = search_openmp(key, 4, &omp4_search_ticks);
        omp4_search_t = omp4_search_ticks / CLOCKS_PER_SEC;
        omp4_total_t = omp4_fee_t + omp4_search_t;

        printf("  [4/4] Pthread (4 threads)...\n");
        pt_fee_t = fee_pthread(4, &pt_fee_ticks);
        pt_found = search_pthread(key, 4, &pt_search_ticks);
        pt_search_t = pt_search_ticks / CLOCKS_PER_SEC;
        pt_total_t = pt_fee_t + pt_search_t;

        printf("\n");
        show_box_top();
        printf("  |              PARALLEL BENCHMARK RESULTS                    |\n");
        show_box_mid();
        printf("  Method       Thr  Fee(s)  Srch(s)  Total(s)  Found  Speedup\n");
        show_box_mid();
        printf("  Sequential     1  %6.4f  %7.4f  %8.4f  %3d    1.00x\n",
               s_fee_t, s_search_t, s_total_t, s_found);
        printf("  OpenMP         2  %6.4f  %7.4f  %8.4f  %3d    %.2fx\n",
               omp2_fee_t, omp2_search_t, omp2_total_t, omp2_found, base_total / omp2_total_t);
        printf("  OpenMP         4  %6.4f  %7.4f  %8.4f  %3d    %.2fx\n",
               omp4_fee_t, omp4_search_t, omp4_total_t, omp4_found, base_total / omp4_total_t);
        printf("  Pthread        4  %6.4f  %7.4f  %8.4f  %3d    %.2fx\n",
               pt_fee_t, pt_search_t, pt_total_t, pt_found, base_total / pt_total_t);
        show_box_bottom();

        printf("\n");
        table_sep();
        printf("  | Method     | Fee Ticks | Search Ticks | Total Ticks | Speedup |\n");
        table_sep();
        printf("  | Sequential | %9ld | %12ld | %11ld |  1.00x  |\n",
               (long)s_fee_ticks, (long)s_search_ticks, (long)(s_total_t * CLOCKS_PER_SEC));
        printf("  | OpenMP x2  | %9ld | %12ld | %11ld | %5.2fx  |\n",
               (long)omp2_fee_ticks, (long)omp2_search_ticks,
               (long)(omp2_total_t * CLOCKS_PER_SEC), base_total / omp2_total_t);
        printf("  | OpenMP x4  | %9ld | %12ld | %11ld | %5.2fx  |\n",
               (long)omp4_fee_ticks, (long)omp4_search_ticks,
               (long)(omp4_total_t * CLOCKS_PER_SEC), base_total / omp4_total_t);
        printf("  | Pthread x4 | %9ld | %12ld | %11ld | %5.2fx  |\n",
               (long)pt_fee_ticks, (long)pt_search_ticks,
               (long)(pt_total_t * CLOCKS_PER_SEC), base_total / pt_total_t);
        table_sep();

        show_info("Each run = Fee calculation + Student search");
        printf("  Keyword \"%s\" matched %d student(s) in all runs\n", key, s_found);
    }
}

int main() {
    int ok;

    seed_data();
    show_welcome();
    pause_screen();

    while (1) {
        ok = do_login();
        if (ok == 0) break;
        if (ok == 1) {
            if (current_user_role == 1) admin_menu();
            else if (current_user_role == 2) student_menu();
        }
    }

    clear_screen();
    show_header();
    printf("\n");
    show_box_top();
    printf("  |     Thank you for using Hostel Management System!          |\n");
    printf("  |          PDC LAB PROJECT - Ch Hamza Younas & Abdullah      |\n");
    printf("  |                      Goodbye!                              |\n");
    show_box_bottom();
    printf("\n");
    return 0;
}
