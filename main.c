/*
 * Stock Management System in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ---------- Constants: keeping the settings in one place ---------- */
#define MAX_ITEMS       100   /* Maximum number of items we can store    */
#define NAME_LEN        50    /* Maximum length of an item name          */
#define CATEGORY_LEN    30    /* Maximum length of a category            */
#define LOW_STOCK_LIMIT 5     /* Quantity below this counts as low stock */
#define INPUT_LEN       100   /* Size of the buffer for reading input    */

/* ---------- Global arrays: storing all stock details ---------- */
/* Each item lives at the same index in all four arrays.                */
char   itemName[MAX_ITEMS][NAME_LEN];
char   itemCategory[MAX_ITEMS][CATEGORY_LEN];
int    itemQuantity[MAX_ITEMS];
double itemPrice[MAX_ITEMS];
int    itemCount = 0;         /* Counting how many items are stored      */

/* ---------- Function prototypes: listing every function first ---------- */
void showMenu(void);
int  readLine(char buffer[], int size);
int  getMenuChoice(void);
int  getInteger(const char prompt[], int min, int max);
double getPrice(const char prompt[]);
void getText(const char prompt[], char buffer[], int size);
int  isLowStock(int quantity);
void printTableHeader(void);
void printItemRow(int index);
void addItem(void);
void viewAllItems(void);
void updateItem(void);
void viewLowStock(void);
void viewValueSummary(void);
void deleteItem(void);
void searchItem(void);
int  containsIgnoreCase(const char text[], const char part[]);

/* ====================================================================
 *  main: running the menu loop until the user chooses Exit
 * ==================================================================== */
int main(void)
{
    int choice = 0;

    printf("=== Small Shop Stock Management System ===\n");

    /* Looping so the program keeps running until Exit (option 6) */
    do {
        showMenu();
        choice = getMenuChoice();

        /* Selecting the right feature for the chosen menu option */
        switch (choice) {
            case 1: addItem();          break;
            case 2: viewAllItems();     break;
            case 3: updateItem();       break;
            case 4: viewLowStock();     break;
            case 5: viewValueSummary(); break;
            case 6: printf("\nExiting program. Goodbye!\n"); break;
            case 7: deleteItem();       break;
            case 8: searchItem();       break;
            default:
                /* Catching invalid menu choices (validation) */
                printf("\nInvalid choice. Please enter a number from 1 to 8.\n");
        }
    } while (choice != 6);

    return 0;
}

/* ====================================================================
 *  Menu and input helpers
 * ==================================================================== */

/* Showing the main menu on the screen */
void showMenu(void)
{
    printf("\n------------- MAIN MENU -------------\n");
    printf("1. Add stock item\n");
    printf("2. View all stock items\n");
    printf("3. Update stock by item number\n");
    printf("4. View low-stock items\n");
    printf("5. View stock value summary\n");
    printf("6. Exit\n");
    printf("7. Delete stock item (challenge)\n");
    printf("8. Search stock item (challenge)\n");
    printf("-------------------------------------\n");
}

/*
 * Reading one line of text safely with fgets (safer than scanf).
 * Removing the newline at the end and clearing any extra characters.
 * Returning 1 if a line was read, or 0 if input has ended (EOF).
 */
int readLine(char buffer[], int size)
{
    int length;
    int ch;

    if (fgets(buffer, size, stdin) == NULL) {
        return 0;                       /* No more input available */
    }

    length = (int)strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';      /* Removing the newline    */
    } else {
        /* Line was too long: throwing away the extra characters */
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discarding leftover input */
        }
    }
    return 1;
}

/*
 * Getting the menu choice. Returning 0 for anything that is not a
 * number, so the main loop shows the "Invalid choice" message.
 * If input ends (EOF), returning 6 so the program exits safely.
 */
int getMenuChoice(void)
{
    char line[INPUT_LEN];
    char *end;
    long value;

    printf("Enter your choice: ");
    if (!readLine(line, sizeof(line))) {
        return 6;                       /* Exiting safely on EOF */
    }

    value = strtol(line, &end, 10);
    if (end == line || *end != '\0') {
        return 0;                       /* Not a valid number    */
    }
    return (int)value;
}

/*
 * Asking for a whole number between min and max.
 * Repeating the question until the user types a valid value.
 * This is how negative quantities are rejected (min = 0).
 */
int getInteger(const char prompt[], int min, int max)
{
    char line[INPUT_LEN];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof(line))) {
            return min;                 /* Input ended: using safe value */
        }

        value = strtol(line, &end, 10);

        if (end == line || *end != '\0') {
            printf("  Error: please enter a whole number.\n");
        } else if (value < min) {
            printf("  Error: value cannot be below %d.\n", min);
        } else if (value > max) {
            printf("  Error: value cannot be above %d.\n", max);
        } else {
            return (int)value;          /* Valid number found */
        }
    }
}

/*
 * Asking for a price. Repeating until the user types a number that
 * is zero or more. This is how negative prices are rejected.
 */
double getPrice(const char prompt[])
{
    char line[INPUT_LEN];
    char *end;
    double value;

    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof(line))) {
            return 0.0;                 /* Input ended: using safe value */
        }

        value = strtod(line, &end);

        if (end == line || *end != '\0') {
            printf("  Error: please enter a number (for example 2.50).\n");
        } else if (value < 0) {
            printf("  Error: price cannot be negative.\n");
        } else if (value > 1000000) {
            printf("  Error: price is too large.\n");
        } else {
            return value;               /* Valid price found */
        }
    }
}

/*
 * Asking for a text value (name or category).
 * Repeating until the user types something that is not empty.
 */
void getText(const char prompt[], char buffer[], int size)
{
    while (1) {
        printf("%s", prompt);
        if (!readLine(buffer, size)) {
            strcpy(buffer, "Unknown");  /* Input ended: using default */
            return;
        }
        if (strlen(buffer) > 0) {
            return;                     /* Text is not empty */
        }
        printf("  Error: this cannot be empty.\n");
    }
}

/* Checking the low-stock rule: quantity below 5 means low stock */
int isLowStock(int quantity)
{
    return quantity < LOW_STOCK_LIMIT;
}

/* ====================================================================
 *  Display helpers
 * ==================================================================== */

/* Printing the column headings for the stock table */
void printTableHeader(void)
{
    printf("\n%-5s %-20s %-15s %8s %20s\n",
           "No.", "Name", "Category", "Qty", "Unit Price (in GBP)");
    printf("----------------------------------------------------------------------------\n");
}

/* Printing one row of the stock table (index is 0-based inside arrays) */
void printItemRow(int index)
{
    printf("%-5d %-20s %-15s %8d %20.2f\n",
           index + 1,                   /* Showing item number from 1 */
           itemName[index],
           itemCategory[index],
           itemQuantity[index],
           itemPrice[index]);
}

/* ====================================================================
 *  Task 1: Add stock item
 * ==================================================================== */
void addItem(void)
{
    printf("\n--- Add Stock Item ---\n");

    /* Checking there is room before adding anything */
    if (itemCount >= MAX_ITEMS) {
        printf("Stock list is full (%d items). Cannot add more.\n", MAX_ITEMS);
        return;
    }

    /* Reading each detail and storing it in the arrays */
    getText("Enter item name: ", itemName[itemCount], NAME_LEN);
    getText("Enter category: ", itemCategory[itemCount], CATEGORY_LEN);
    itemQuantity[itemCount] = getInteger("Enter quantity: ", 0, 1000000);
    itemPrice[itemCount]    = getPrice("Enter unit price (in GBP): ");

    itemCount++;                        /* Counting the new item */
    printf("Item added successfully (Item number %d).\n", itemCount);
}

/* ====================================================================
 *  Task 2: View all stock items
 * ==================================================================== */
void viewAllItems(void)
{
    int i;

    printf("\n--- All Stock Items ---\n");

    if (itemCount == 0) {
        printf("No stock items have been added yet.\n");
        return;
    }

    printTableHeader();
    /* Looping through every stored item and printing it */
    for (i = 0; i < itemCount; i++) {
        printItemRow(i);
    }
}

/* ====================================================================
 *  Task 3: Update stock by item number
 * ==================================================================== */
void updateItem(void)
{
    int number;
    int index;
    int option;

    printf("\n--- Update Stock ---\n");

    if (itemCount == 0) {
        printf("No stock items to update.\n");
        return;
    }

    /* Asking for the item number (wide range so we can say "not found") */
    number = getInteger("Enter item number to update: ", -1000000, 1000000);

    /* Checking that the item number exists in the stock list */
    if (number < 1 || number > itemCount) {
        printf("Item not found\n");
        return;
    }

    index = number - 1;                 /* Changing to array position */
    printf("Selected item:");
    printTableHeader();
    printItemRow(index);

    printf("\n1. Update quantity\n2. Update unit price\n");
    option = getInteger("Choose what to update (1 or 2): ", 1, 2);

    /* Changing the chosen value, with validation */
    if (option == 1) {
        itemQuantity[index] = getInteger("Enter new quantity: ", 0, 1000000);
    } else {
        itemPrice[index] = getPrice("Enter new unit price (in GBP): ");
    }

    printf("Stock updated successfully\n");
}

/* ====================================================================
 *  Task 4: View low-stock items
 * ==================================================================== */
void viewLowStock(void)
{
    int i;
    int found = 0;                      /* Counting low-stock items */

    printf("\n--- Low-Stock Items (quantity below %d) ---\n", LOW_STOCK_LIMIT);

    /* Checking every item against the low-stock rule */
    for (i = 0; i < itemCount; i++) {
        if (isLowStock(itemQuantity[i])) {
            printf("Warning: %s is low in stock. (Quantity: %d)\n",
                   itemName[i], itemQuantity[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("No low-stock items found.\n");
    }
}

/* ====================================================================
 *  Task 5: View stock value summary
 * ==================================================================== */
void viewValueSummary(void)
{
    int i;
    int lowCount = 0;
    double itemValue;
    double totalValue = 0.0;

    printf("\n--- Stock Value Summary ---\n");

    if (itemCount == 0) {
        printf("No stock items yet.\n");
        printf("Number of stock items: 0\n");
        printf("Number of low-stock items: 0\n");
        printf("Total stock value (in GBP): 0.00\n");
        return;
    }

    printf("\n%-5s %-20s %8s %20s %20s\n",
           "No.", "Name", "Qty", "Unit Price (in GBP)", "Item Value (in GBP)");
    printf("-------------------------------------------------------------------------------\n");

    /* Calculating item value = quantity x unit price for each item */
    for (i = 0; i < itemCount; i++) {
        itemValue = itemQuantity[i] * itemPrice[i];
        totalValue += itemValue;        /* Adding to the running total */

        if (isLowStock(itemQuantity[i])) {
            lowCount++;                 /* Counting low-stock items */
        }

        printf("%-5d %-20s %8d %20.2f %20.2f\n",
               i + 1, itemName[i], itemQuantity[i], itemPrice[i], itemValue);
    }

    printf("-------------------------------------------------------------------------------\n");
    printf("Number of stock items:              %d\n", itemCount);
    printf("Number of low-stock items:          %d\n", lowCount);
    printf("Total stock value (in GBP):         %.2f\n", totalValue);
}

/* ====================================================================
 *  Task 7 (challenge): Delete stock item
 * ==================================================================== */
void deleteItem(void)
{
    int number;
    int i;

    printf("\n--- Delete Stock Item ---\n");

    if (itemCount == 0) {
        printf("No stock items to delete.\n");
        return;
    }

    number = getInteger("Enter item number to delete: ", -1000000, 1000000);

    /* Checking that the item number exists */
    if (number < 1 || number > itemCount) {
        printf("Item not found\n");
        return;
    }

    printf("Deleting item: %s\n", itemName[number - 1]);

    /* Shifting every later item one place left to fill the gap */
    for (i = number - 1; i < itemCount - 1; i++) {
        strcpy(itemName[i], itemName[i + 1]);
        strcpy(itemCategory[i], itemCategory[i + 1]);
        itemQuantity[i] = itemQuantity[i + 1];
        itemPrice[i]    = itemPrice[i + 1];
    }

    itemCount--;                        /* Reducing the item count */
    printf("Item deleted successfully. Item numbers have been updated.\n");
}

/* ====================================================================
 *  Task 8 (challenge): Search stock item
 * ==================================================================== */

/*
 * Checking if "part" appears inside "text", ignoring upper/lower case.
 * Returning 1 if found, otherwise 0.
 */
int containsIgnoreCase(const char text[], const char part[])
{
    int i, j;
    int textLen = (int)strlen(text);
    int partLen = (int)strlen(part);

    /* Sliding the search text along the item name, one position at a time */
    for (i = 0; i + partLen <= textLen; i++) {
        for (j = 0; j < partLen; j++) {
            if (tolower((unsigned char)text[i + j]) !=
                tolower((unsigned char)part[j])) {
                break;                  /* Mismatch: trying next position */
            }
        }
        if (j == partLen) {
            return 1;                   /* Whole search text matched */
        }
    }
    return 0;
}

/* Searching by item number (if a number is typed) or by item name */
void searchItem(void)
{
    char line[INPUT_LEN];
    char *end;
    long number;
    int i;
    int found = 0;

    printf("\n--- Search Stock Item ---\n");

    if (itemCount == 0) {
        printf("No stock items to search.\n");
        return;
    }

    getText("Enter item number or item name: ", line, sizeof(line));

    number = strtol(line, &end, 10);

    if (end != line && *end == '\0') {
        /* Searching by item number */
        if (number >= 1 && number <= itemCount) {
            printTableHeader();
            printItemRow((int)number - 1);
            found = 1;
        }
    } else {
        /* Searching by item name (partial match, ignoring case) */
        for (i = 0; i < itemCount; i++) {
            if (containsIgnoreCase(itemName[i], line)) {
                if (found == 0) {
                    printTableHeader();
                }
                printItemRow(i);
                found++;
            }
        }
    }

    if (!found) {
        printf("Item not found\n");
    }
}
