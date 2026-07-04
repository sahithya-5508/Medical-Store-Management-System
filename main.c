#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define CURRENT_YEAR 2026

struct Medicine {
    int id;
    char name[50];
    float price;
    int quantity;
    int sold;
    int expiry;
};

struct Medicine m[MAX];
int count = 0;

// ---------- UI ----------
void line() {
    printf("+------------------------------------------+\n");
}

void title(char t[]) {
    line();
    printf("| %-40s |\n", t);
    line();
}

// ---------- LOGIN ----------
int login() {
    char user[20], pass[20];
    char u[20], p[20];

    FILE *fp = fopen("login.txt", "r");
    if(fp == NULL) {
        printf("login.txt not found!\n");
        return 0;
    }

    title("LOGIN");

    printf("Username: ");
    scanf("%s", user);
    printf("Password: ");
    scanf("%s", pass);

    while(fscanf(fp, "%s %s", u, p) != EOF) {
        if(strcmp(user, u) == 0 && strcmp(pass, p) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// ---------- ADD ----------
void add() {
    title("ADD MEDICINE");

    printf("Enter ID Name Price Quantity ExpiryYear:\n");
    scanf("%d %s %f %d %d",
          &m[count].id,
          m[count].name,
          &m[count].price,
          &m[count].quantity,
          &m[count].expiry);

    m[count].sold = 0;
    count++;

    printf("Medicine added successfully!\n");
}

// ---------- DISPLAY (RECURSION) ----------
void displayRec(int i) {
    if(i == count) return;

    printf("| %-4d %-10s %-7.2f %-5d %-6d |\n",
           m[i].id, m[i].name, m[i].price,
           m[i].quantity, m[i].expiry);

    displayRec(i + 1);
}

void display() {
    title("MEDICINE LIST");

    printf("| ID   NAME       PRICE   QTY   EXP   |\n");
    line();

    displayRec(0);

    line();

    // Alerts
    for(int i = 0; i < count; i++) {
        if(m[i].quantity < 5)
            printf("⚠ Low stock: %s\n", m[i].name);

        if(m[i].expiry < CURRENT_YEAR)
            printf("⛔ Expired: %s\n", m[i].name);
    }
}

// ---------- SORT ----------
void sort() {
    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if(m[j].id > m[j + 1].id) {
                struct Medicine t = m[j];
                m[j] = m[j + 1];
                m[j + 1] = t;
            }
        }
    }
}

// ---------- LINEAR SEARCH ----------
void search() {
    int id, found = 0;
    printf("Enter ID: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++) {
        if(m[i].id == id) {
            printf("Found: %s | Rs %.2f | Qty %d\n",
                   m[i].name, m[i].price, m[i].quantity);
            found = 1;
        }
    }

    if(!found) printf("Not found\n");
}

// ---------- BINARY SEARCH ----------
void binarySearch() {
    int id, low = 0, high = count - 1, mid;

    printf("Enter ID: ");
    scanf("%d", &id);

    sort();

    while(low <= high) {
        mid = (low + high) / 2;

        if(m[mid].id == id) {
            printf("Found: %s | Rs %.2f | Qty %d\n",
                   m[mid].name, m[mid].price, m[mid].quantity);
            return;
        }
        else if(id < m[mid].id)
            high = mid - 1;
        else
            low = mid + 1;
    }

    printf("Not found\n");
}

// ---------- BILL ----------
void bill() {
    int id, qty;

    title("BILLING");

    printf("Enter ID and quantity: ");
    scanf("%d %d", &id, &qty);

    for(int i = 0; i < count; i++) {
        if(m[i].id == id) {
            if(m[i].quantity >= qty) {
                float total = qty * m[i].price;

                FILE *fs = fopen("sales.txt", "a");
                fprintf(fs, "%s %d %.2f\n", m[i].name, qty, total);
                fclose(fs);

                m[i].quantity -= qty;
                m[i].sold += qty;

                line();
                printf("| BILL DETAILS                         |\n");
                line();
                printf("| Name : %-30s |\n", m[i].name);
                printf("| Qty  : %-30d |\n", qty);
                printf("| Total: Rs %-25.2f |\n", total);
                line();

            } else {
                printf("Insufficient stock\n");
            }
            return;
        }
    }

    printf("Medicine not found\n");
}

// ---------- UPDATE ----------
void update() {
    int id;

    printf("Enter ID: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++) {
        if(m[i].id == id) {
            printf("Enter new price and quantity:\n");
            scanf("%f %d", &m[i].price, &m[i].quantity);
            printf("Updated successfully\n");
            return;
        }
    }

    printf("Not found\n");
}

// ---------- DELETE ----------
void deleteMed() {
    int id;

    printf("Enter ID: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++) {
        if(m[i].id == id) {
            for(int j = i; j < count - 1; j++)
                m[j] = m[j + 1];

            count--;
            printf("Deleted successfully\n");
            return;
        }
    }

    printf("Not found\n");
}

// ---------- TOP SELLING ----------
void topSelling() {
    int max = 0, index = -1;

    for(int i = 0; i < count; i++) {
        if(m[i].sold > max) {
            max = m[i].sold;
            index = i;
        }
    }

    if(index != -1)
        printf("Top Selling: %s (%d sold)\n",
               m[index].name, m[index].sold);
    else
        printf("No sales yet\n");
}

// ---------- SAVE ----------
void save() {
    FILE *fp = fopen("med.txt", "w");

    for(int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %f %d %d %d\n",
                m[i].id,
                m[i].name,
                m[i].price,
                m[i].quantity,
                m[i].sold,
                m[i].expiry);
    }

    fclose(fp);
}

// ---------- LOAD ----------
void load() {
    FILE *fp = fopen("med.txt", "r");

    if(fp == NULL) return;

    while(fscanf(fp, "%d %s %f %d %d %d",
          &m[count].id,
          m[count].name,
          &m[count].price,
          &m[count].quantity,
          &m[count].sold,
          &m[count].expiry) != EOF) {
        count++;
    }

    fclose(fp);
}

// ---------- MAIN ----------
int main() {
    int ch;

    if(!login()) {
        printf("Invalid login\n");
        return 0;
    }

    load();

    while(1) {
        title("MEDICAL STORE MENU");

        printf("| 1. Add Medicine                     |\n");
        printf("| 2. Display                          |\n");
        printf("| 3. Search (Linear)                  |\n");
        printf("| 4. Search (Binary)                  |\n");
        printf("| 5. Billing                          |\n");
        printf("| 6. Update                           |\n");
        printf("| 7. Delete                           |\n");
        printf("| 8. Top Selling                      |\n");
        printf("| 9. Save                             |\n");
        printf("| 10. Exit                            |\n");

        line();

        printf("Enter choice: ");
        scanf("%d", &ch);

        switch(ch) {
            case 1: add(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: binarySearch(); break;
            case 5: bill(); break;
            case 6: update(); break;
            case 7: deleteMed(); break;
            case 8: topSelling(); break;
            case 9: save(); break;
            case 10: save(); exit(0);
            default: printf("Invalid choice\n");
        }
    }
}
