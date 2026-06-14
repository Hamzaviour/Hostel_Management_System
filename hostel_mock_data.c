/*
 * HOSTEL MOCK DATA - PDC LAB PROJECT
 * Made by: Ch Hamza Younas & Abdullah
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hostel_data.h"

int student_count = 0;
int room_count = 0;
int complaint_count = 0;
int gate_log_count = 0;
int attendance_count = 0;
int current_user_role = 0;
int current_student_idx = -1;

int    s_id[MAX_STUDENTS];
char   s_name[MAX_STUDENTS][MAX_NAME];
char   s_roll[MAX_STUDENTS][MAX_ROLL];
char   s_phone[MAX_STUDENTS][MAX_PHONE];
char   s_emergency[MAX_STUDENTS][MAX_NAME];
char   s_password[MAX_STUDENTS][20];
int    s_room_id[MAX_STUDENTS];
int    s_active[MAX_STUDENTS];
float  s_rent_due[MAX_STUDENTS];
float  s_mess_due[MAX_STUDENTS];
float  s_utility_due[MAX_STUDENTS];
int    s_rent_paid[MAX_STUDENTS];
int    s_mess_paid[MAX_STUDENTS];
char   s_last_pay_date[MAX_STUDENTS][20];
int    s_mess_off_days[MAX_STUDENTS];

int    r_id[MAX_ROOMS];
char   r_number[MAX_ROOMS][10];
int    r_floor[MAX_ROOMS];
char   r_type[MAX_ROOMS][20];
int    r_ac[MAX_ROOMS];
int    r_capacity[MAX_ROOMS];
int    r_occupied[MAX_ROOMS];
int    r_beds[MAX_ROOMS];
int    r_chairs[MAX_ROOMS];
int    r_fans[MAX_ROOMS];
int    r_tables[MAX_ROOMS];
float  r_rent[MAX_ROOMS];
int    r_active[MAX_ROOMS];

int    c_id[MAX_COMPLAINTS];
int    c_student_idx[MAX_COMPLAINTS];
char   c_text[MAX_COMPLAINTS][MAX_TEXT];
int    c_status[MAX_COMPLAINTS];

int    g_student_idx[MAX_GATE_LOGS];
char   g_type[MAX_GATE_LOGS][10];
char   g_time[MAX_GATE_LOGS][30];

int    a_student_idx[MAX_ATTENDANCE];
char   a_date[MAX_ATTENDANCE][15];
int    a_present[MAX_ATTENDANCE];

char mess_menu[7][3][100];

void seed_data() {
    int i, d;

    /* rooms */
    srand(42);
    for (i = 0; i < 15; i++) {
        r_id[i] = i + 1;
        sprintf(r_number[i], "R-%03d", 101 + i);
        r_floor[i] = (i / 5) + 1;
        if (i % 2 == 0) strcpy(r_type[i], "2-seater");
        else strcpy(r_type[i], "4-seater");
        r_ac[i] = (i % 3 == 0) ? 1 : 0;
        r_capacity[i] = (i % 2 == 0) ? 2 : 4;
        r_occupied[i] = 0;
        r_beds[i] = r_capacity[i];
        r_chairs[i] = r_capacity[i];
        r_fans[i] = 2;
        r_tables[i] = 1;
        r_rent[i] = r_ac[i] ? 18000 : 12000;
        r_active[i] = 1;
        room_count++;
    }

    /* students */
    strcpy(s_name[0], "Ali Hassan");      strcpy(s_roll[0], "UCP-BSAI-1001");
    strcpy(s_name[1], "Fatima Malik");    strcpy(s_roll[1], "UCP-BSAI-1002");
    strcpy(s_name[2], "Usman Ahmed");     strcpy(s_roll[2], "UCP-BSAI-1003");
    strcpy(s_name[3], "Ayesha Khan");     strcpy(s_roll[3], "UCP-BSAI-1004");
    strcpy(s_name[4], "Bilal Raza");      strcpy(s_roll[4], "UCP-BSAI-1005");
    strcpy(s_name[5], "Hamza Younas");    strcpy(s_roll[5], "UCP-BSAI-1006");
    strcpy(s_name[6], "Abdullah Khan");   strcpy(s_roll[6], "UCP-BSAI-1007");
    strcpy(s_name[7], "Sana Iqbal");      strcpy(s_roll[7], "UCP-BSAI-1008");
    strcpy(s_name[8], "Zain Butt");       strcpy(s_roll[8], "UCP-BSAI-1009");
    strcpy(s_name[9], "Hira Nawaz");     strcpy(s_roll[9], "UCP-BSAI-1010");

    for (i = 0; i < 10; i++) {
        s_id[i] = i + 1;
        s_active[i] = 1;
        strcpy(s_password[i], "student123");
        sprintf(s_phone[i], "0300-%07d", 1000000 + i);
        sprintf(s_emergency[i], "Parent %d", i + 1);
        s_room_id[i] = i + 1;
        r_occupied[i] = 1;
        s_rent_due[i] = r_rent[i];
        s_mess_due[i] = 8500;
        s_utility_due[i] = 1500;
        s_rent_paid[i] = (i % 3 == 0) ? 0 : 1;
        s_mess_paid[i] = (i % 4 == 0) ? 0 : 1;
        strcpy(s_last_pay_date[i], "2026-05-15");
        s_mess_off_days[i] = 0;
        student_count++;
    }

    /* mess menu */
    for (d = 0; d < 7; d++) {
        sprintf(mess_menu[d][0], "Day %d Breakfast: Paratha + Tea", d + 1);
        sprintf(mess_menu[d][1], "Day %d Lunch: Biryani + Raita", d + 1);
        sprintf(mess_menu[d][2], "Day %d Dinner: Karahi + Naan", d + 1);
    }

    /* sample complaints */
    c_id[0] = 1;
    c_student_idx[0] = 0;
    strcpy(c_text[0], "Wi-Fi not working");
    c_status[0] = 0;
    complaint_count = 1;

    c_id[1] = 2;
    c_student_idx[1] = 3;
    strcpy(c_text[1], "Fan not working");
    c_status[1] = 1;
    complaint_count = 2;
}
