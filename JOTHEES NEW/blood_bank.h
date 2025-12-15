#ifndef BLOOD_BANK_H
#define BLOOD_BANK_H

#include <stdio.h>

#define NAME_LEN 100
#define GROUP_LEN 4

typedef struct Donor {
    int id;
    char name[NAME_LEN];
    char blood_group[GROUP_LEN];
    int age;
    char contact[32];
    struct Donor *next;
} Donor;

/* Inventory: fixed 8 groups */
extern const char *BLOOD_GROUPS[8];

/* Core operations */
void add_donor_interactive(void);
void display_donors(void);
void search_by_blood_group_interactive(void);
void update_donor_interactive(void);
void delete_donor_interactive(void);
void donate_blood_interactive(void);
void issue_blood_interactive(void);
void display_inventory(void);

/* Persistence & helpers */
void save_data(void);
void load_data(void);
void free_all(void);
void clear_stdin(void);

#endif /* BLOOD_BANK_H */
