#include <stdio.h>
#include <string.h>

struct Expense {
    char title[40];
    char category[20];
    float amount;
    int day;
};

struct CategoryBudget {
    char category[20];
    float budgetLimit;
    float spent;
};

int main() {
    struct Expense e[100];
    struct CategoryBudget b[4] = {
        {"Food", 5000, 0},
        {"Transport", 2000, 0},
        {"Study", 3000, 0},
        {"Personal", 4000, 0}
    };

    int n = 0, choice, i, found, day;
    float amount;

    do {
        printf("\n===== BUDGET GUARD =====\n");
        printf("1. Add Expense\n");
        printf("2. View Budget Report\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

        case 1:
            if(n >= 100) {
                printf("Expense limit reached!\n");
                break;
            }

            printf("Enter expense title: ");
            scanf(" %39[^\n]", e[n].title);

            printf("\nCategories:\n");
            printf("Food\nTransport\nStudy\nPersonal\n");
            printf("Enter category: ");
            scanf(" %19s", e[n].category);

            found = 0;

            for(i = 0; i < 4; i++) {
                if(strcmp(e[n].category, b[i].category) == 0) {
                    found = 1;
                    break;
                }
            }

            if(!found) {
                printf("Invalid category!\n");
                break;
            }

            printf("Enter amount: ");
            scanf("%f", &amount);

            if(amount <= 0) {
                printf("Invalid amount! Enter positive amount.\n");
                break;
            }

            printf("Enter day (1-31): ");
            scanf("%d", &day);

            if(day < 1 || day > 31) {
                printf("Invalid day!\n");
                break;
            }

            e[n].amount = amount;
            e[n].day = day;

            b[i].spent += amount;
            n++;

            printf("Expense added successfully!\n");

            if(b[i].spent >= b[i].budgetLimit) {
                printf("WARNING: Budget exceeded for %s!\n",
                       b[i].category);
            }
            else if(b[i].spent >= b[i].budgetLimit * 0.8) {
                printf("Warning: Approaching budget limit!\n");
            }

            break;

        case 2:
            printf("\n===== BUDGET REPORT =====\n");

            for(i = 0; i < 4; i++) {
                printf("\nCategory: %s\n", b[i].category);
                printf("Budget Limit: %.2f\n", b[i].budgetLimit);
                printf("Total Spent: %.2f\n", b[i].spent);

                if(b[i].spent > b[i].budgetLimit) {
                    printf("Status: EXCEEDED\n");
                    printf("Extra Spent: %.2f\n",
                           b[i].spent - b[i].budgetLimit);
                }
                else {
                    printf("Remaining Budget: %.2f\n",
                           b[i].budgetLimit - b[i].spent);
                }
            }
            break;

        case 3:
            printf("Thank you for using Budget Guard!\n");
            break;

        default:
            printf("Invalid choice!\n");
        }

    } while(choice != 3);

    return 0;
}