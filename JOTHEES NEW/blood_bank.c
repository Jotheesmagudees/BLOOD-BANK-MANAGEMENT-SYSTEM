#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "blood_bank.h"

const char *BLOOD_GROUPS[8] = {"A+","A-","B+","B-","AB+","AB-","O+","O-"};
static int inventory[8] = {0};
static Donor *head = NULL;
static int next_id = 1;

static int group_index(const char *g) {
    for (int i = 0; i < 8; ++i) if (strcmp(BLOOD_GROUPS[i], g) == 0) return i;
    return -1;
}

void clear_stdin(void) { int c; while ((c = getchar()) != '\n' && c != EOF); }

void add_donor_interactive(void) {
    Donor *d = malloc(sizeof(Donor));
    if (!d) { perror("malloc"); return; }
    d->id = next_id++;
    printf("Enter name: "); fgets(d->name, NAME_LEN, stdin); d->name[strcspn(d->name, "\n")] = 0;
    printf("Enter blood group (A+,A-,B+,B-,AB+,AB-,O+,O-): "); fgets(d->blood_group, GROUP_LEN, stdin); d->blood_group[strcspn(d->blood_group, "\n")] = 0;
    printf("Enter age: "); if (scanf("%d", &d->age) != 1) { clear_stdin(); free(d); printf("Invalid age.\n"); return; }
    clear_stdin();
    printf("Enter contact: "); fgets(d->contact, sizeof(d->contact), stdin); d->contact[strcspn(d->contact, "\n")] = 0;
    d->next = head; head = d;
    int idx = group_index(d->blood_group);
    if (idx >= 0) {
        int units;
        printf("Initial donation units to add to inventory (0 if none): ");
        if (scanf("%d", &units) == 1) { inventory[idx] += units; } clear_stdin();
    }
    printf("Donor registered with ID %d\n", d->id);
}

void display_donors(void) {
    if (!head) { printf("No donors registered.\n"); return; }
    printf("\nDonors:\n");
    Donor *p = head;
    while (p) {
        printf("ID:%d | %s | %s | Age:%d | Contact:%s\n", p->id, p->name, p->blood_group, p->age, p->contact);
        p = p->next;
    }
}

void search_by_blood_group_interactive(void) {
    char g[GROUP_LEN];
    printf("Enter blood group to search: "); fgets(g, GROUP_LEN, stdin); g[strcspn(g, "\n")] = 0;
    Donor *p = head; int found = 0;
    while (p) { if (strcmp(p->blood_group, g) == 0) { printf("ID:%d | %s | Age:%d | Contact:%s\n", p->id, p->name, p->age, p->contact); found=1; } p=p->next; }
    if (!found) printf("No donors with group %s\n", g);
}

void update_donor_interactive(void) {
    int id; printf("Enter donor ID to update: "); if (scanf("%d", &id) != 1) { clear_stdin(); return; } clear_stdin();
    Donor *p = head;
    while (p && p->id != id) p = p->next;
    if (!p) { printf("Donor not found.\n"); return; }
    printf("Update name (leave blank to keep '%s'): ", p->name);
    char tmp[NAME_LEN]; fgets(tmp, NAME_LEN, stdin); if (tmp[0] != '\n') { tmp[strcspn(tmp, "\n")] = 0; strncpy(p->name, tmp, NAME_LEN); }
    printf("Update contact (leave blank to keep '%s'): ", p->contact); fgets(tmp, NAME_LEN, stdin); if (tmp[0] != '\n') { tmp[strcspn(tmp, "\n")] = 0; strncpy(p->contact, tmp, sizeof(p->contact)); }
    printf("Donor updated.\n");
}

void delete_donor_interactive(void) {
    int id; printf("Enter donor ID to delete: "); if (scanf("%d", &id) != 1) { clear_stdin(); return; } clear_stdin();
    Donor **pp = &head; while (*pp && (*pp)->id != id) pp = &(*pp)->next;
    if (!*pp) { printf("Donor not found.\n"); return; }
    Donor *rem = *pp; *pp = rem->next; free(rem); printf("Donor deleted.\n");
}

void donate_blood_interactive(void) {
    int id; printf("Enter donor ID who donates: "); if (scanf("%d", &id) != 1) { clear_stdin(); return; } clear_stdin();
    Donor *p = head; while (p && p->id != id) p = p->next;
    if (!p) { printf("Donor not found.\n"); return; }
    int units; printf("Enter units donated: "); if (scanf("%d", &units) != 1) { clear_stdin(); return; } clear_stdin();
    int idx = group_index(p->blood_group);
    if (idx >= 0) { inventory[idx] += units; printf("Added %d units to inventory for %s.\n", units, p->blood_group); }
}

void issue_blood_interactive(void) {
    char g[GROUP_LEN]; int units;
    printf("Enter blood group to issue: "); fgets(g, GROUP_LEN, stdin); g[strcspn(g, "\n")] = 0;
    printf("Enter units required: "); if (scanf("%d", &units) != 1) { clear_stdin(); return; } clear_stdin();
    int idx = group_index(g);
    if (idx < 0) { printf("Invalid blood group.\n"); return; }
    if (inventory[idx] >= units) { inventory[idx] -= units; printf("Issued %d units of %s.\n", units, g); }
    else printf("Insufficient units. Available: %d\n", inventory[idx]);
}

void display_inventory(void) {
    printf("\nInventory:\n");
    for (int i = 0; i < 8; ++i) printf("%s : %d units\n", BLOOD_GROUPS[i], inventory[i]);
}

void save_data(void) {
    FILE *f = fopen("donors.bin", "wb");
    if (!f) { perror("fopen donors.bin"); return; }
    /* write next_id and inventory */
    fwrite(&next_id, sizeof(next_id), 1, f);
    fwrite(inventory, sizeof(inventory), 1, f);
    /* count donors */
    int count = 0; Donor *p = head; while (p) { count++; p = p->next; }
    fwrite(&count, sizeof(count), 1, f);
    p = head; while (p) { fwrite(p, sizeof(Donor), 1, f); p = p->next; }
    fclose(f);
}

void load_data(void) {
    FILE *f = fopen("donors.bin", "rb");
    if (!f) return; /* no data yet */
    if (fread(&next_id, sizeof(next_id), 1, f) != 1) { fclose(f); return; }
    fread(inventory, sizeof(inventory), 1, f);
    int count = 0; fread(&count, sizeof(count), 1, f);
    for (int i = 0; i < count; ++i) {
        Donor tmp; if (fread(&tmp, sizeof(Donor), 1, f) != 1) break;
        Donor *d = malloc(sizeof(Donor)); if (!d) break;
        *d = tmp; d->next = head; head = d;
    }
    fclose(f);
}

void free_all(void) {
    Donor *p = head;
    while (p) { Donor *n = p->next; free(p); p = n; }
    head = NULL;
}
