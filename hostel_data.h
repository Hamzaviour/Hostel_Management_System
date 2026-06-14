/*
 * hostel_data.h - PDC LAB PROJECT
 * Made by: Ch Hamza Younas & Abdullah
 */

#ifndef HOSTEL_DATA_H
#define HOSTEL_DATA_H

#define MAX_STUDENTS   200
#define MAX_ROOMS       80
#define MAX_COMPLAINTS 300
#define MAX_GATE_LOGS  500
#define MAX_ATTENDANCE 500
#define MAX_NAME        60
#define MAX_ROLL        20
#define MAX_PHONE       20
#define MAX_TEXT       200

extern int student_count;
extern int room_count;
extern int complaint_count;
extern int gate_log_count;
extern int attendance_count;
extern int current_user_role;
extern int current_student_idx;

extern int    s_id[MAX_STUDENTS];
extern char   s_name[MAX_STUDENTS][MAX_NAME];
extern char   s_roll[MAX_STUDENTS][MAX_ROLL];
extern char   s_phone[MAX_STUDENTS][MAX_PHONE];
extern char   s_emergency[MAX_STUDENTS][MAX_NAME];
extern char   s_password[MAX_STUDENTS][20];
extern int    s_room_id[MAX_STUDENTS];
extern int    s_active[MAX_STUDENTS];
extern float  s_rent_due[MAX_STUDENTS];
extern float  s_mess_due[MAX_STUDENTS];
extern float  s_utility_due[MAX_STUDENTS];
extern int    s_rent_paid[MAX_STUDENTS];
extern int    s_mess_paid[MAX_STUDENTS];
extern char   s_last_pay_date[MAX_STUDENTS][20];
extern int    s_mess_off_days[MAX_STUDENTS];

extern int    r_id[MAX_ROOMS];
extern char   r_number[MAX_ROOMS][10];
extern int    r_floor[MAX_ROOMS];
extern char   r_type[MAX_ROOMS][20];
extern int    r_ac[MAX_ROOMS];
extern int    r_capacity[MAX_ROOMS];
extern int    r_occupied[MAX_ROOMS];
extern int    r_beds[MAX_ROOMS];
extern int    r_chairs[MAX_ROOMS];
extern int    r_fans[MAX_ROOMS];
extern int    r_tables[MAX_ROOMS];
extern float  r_rent[MAX_ROOMS];
extern int    r_active[MAX_ROOMS];

extern int    c_id[MAX_COMPLAINTS];
extern int    c_student_idx[MAX_COMPLAINTS];
extern char   c_text[MAX_COMPLAINTS][MAX_TEXT];
extern int    c_status[MAX_COMPLAINTS];

extern int    g_student_idx[MAX_GATE_LOGS];
extern char   g_type[MAX_GATE_LOGS][10];
extern char   g_time[MAX_GATE_LOGS][30];

extern int    a_student_idx[MAX_ATTENDANCE];
extern char   a_date[MAX_ATTENDANCE][15];
extern int    a_present[MAX_ATTENDANCE];

extern char mess_menu[7][3][100];

void seed_data(void);
void pdc_test(void);

#endif
