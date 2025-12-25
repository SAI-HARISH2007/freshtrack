#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define FILENAME "inventory.txt"
#define MAX_NAME 100
#define MAX_CATEGORY 50

// Structure for item details
typedef struct {
    int id;
    char name[MAX_NAME];
    char category[MAX_CATEGORY];
    int quantity;
    float pricePerUnit;
    float totalPrice;
} Item;

// Structure for inventory management
typedef struct {
    Item *items;
    int count;
    int capacity;
} Inventory;

// Function prototypes
Inventory* initInventory();
void freeInventory(Inventory *inv);
void loadFromFile(Inventory *inv);
void saveToFile(Inventory *inv);
void addItem(Inventory *inv);
void updateItem(Inventory *inv);
void deleteItem(Inventory *inv);
void viewAllItems(Inventory *inv);
void searchByName(Inventory *inv);
void searchByCategory(Inventory *inv);
void displayMenu();
void clearInputBuffer();
int getValidInt(const char *prompt);
float getValidFloat(const char *prompt);
void getValidString(const char *prompt, char *str, int maxLen);
int generateUniqueID(Inventory *inv);

int main() {
    Inventory *inventory = initInventory();
    loadFromFile(inventory);
    
    int choice;
    
    printf("\n========================================\n");
    printf("   GROCERY STORE MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    
    do {
        displayMenu();
        choice = getValidInt("Enter your choice: ");
        
        switch(choice) {
            case 1:
                addItem(inventory);
                break;
            case 2:
                updateItem(inventory);
                break;
            case 3:
                deleteItem(inventory);
                break;
            case 4:
                viewAllItems(inventory);
                break;
            case 5:
                searchByName(inventory);
                break;
            case 6:
                searchByCategory(inventory);
                break;
            case 7:
                printf("\nSaving data and exiting...\n");
                saveToFile(inventory);
                printf("Thank you for using the system!\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while(choice != 7);
    
    freeInventory(inventory);
    return 0;
}

// Initialize inventory with dynamic memory
Inventory* initInventory() {
    Inventory *inv = (Inventory*)malloc(sizeof(Inventory));
    if(inv == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    
    inv->capacity = 10;
    inv->count = 0;
    inv->items = (Item*)malloc(inv->capacity * sizeof(Item));
    
    if(inv->items == NULL) {
        printf("Memory allocation failed!\n");
        free(inv);
        exit(1);
    }
    
    return inv;
}

// Free dynamically allocated memory
void freeInventory(Inventory *inv) {
    if(inv != NULL) {
        if(inv->items != NULL) {
            free(inv->items);
        }
        free(inv);
    }
}

// Load inventory from file
void loadFromFile(Inventory *inv) {
    FILE *file = fopen(FILENAME, "r");
    if(file == NULL) {
        printf("No existing inventory file found. Starting fresh.\n");
        return;
    }
    
    Item temp;
    while(fscanf(file, "%d|%[^|]|%[^|]|%d|%f|%f\n", 
                 &temp.id, temp.name, temp.category, 
                 &temp.quantity, &temp.pricePerUnit, &temp.totalPrice) == 6) {
        
        // Expand capacity if needed
        if(inv->count >= inv->capacity) {
            inv->capacity *= 2;
            inv->items = (Item*)realloc(inv->items, inv->capacity * sizeof(Item));
            if(inv->items == NULL) {
                printf("Memory reallocation failed!\n");
                fclose(file);
                exit(1);
            }
        }
        
        inv->items[inv->count++] = temp;
    }
    
    fclose(file);
    printf("Loaded %d items from inventory.\n", inv->count);
}

// Save inventory to file
void saveToFile(Inventory *inv) {
    FILE *file = fopen(FILENAME, "w");
    if(file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    
    for(int i = 0; i < inv->count; i++) {
        fprintf(file, "%d|%s|%s|%d|%.2f|%.2f\n",
                inv->items[i].id,
                inv->items[i].name,
                inv->items[i].category,
                inv->items[i].quantity,
                inv->items[i].pricePerUnit,
                inv->items[i].totalPrice);
    }
    
    fclose(file);
}

// Generate unique ID
int generateUniqueID(Inventory *inv) {
    int maxID = 0;
    for(int i = 0; i < inv->count; i++) {
        if(inv->items[i].id > maxID) {
            maxID = inv->items[i].id;
        }
    }
    return maxID + 1;
}

// Add new item
void addItem(Inventory *inv) {
    printf("\n========== ADD NEW ITEM ==========\n");
    
    // Expand capacity if needed
    if(inv->count >= inv->capacity) {
        inv->capacity *= 2;
        inv->items = (Item*)realloc(inv->items, inv->capacity * sizeof(Item));
        if(inv->items == NULL) {
            printf("Memory reallocation failed!\n");
            exit(1);
        }
    }
    
    Item newItem;
    newItem.id = generateUniqueID(inv);
    
    printf("Item ID (Auto-generated): %d\n", newItem.id);
    getValidString("Enter item name: ", newItem.name, MAX_NAME);
    getValidString("Enter category: ", newItem.category, MAX_CATEGORY);
    newItem.quantity = getValidInt("Enter quantity: ");
    newItem.pricePerUnit = getValidFloat("Enter price per unit: ");
    newItem.totalPrice = newItem.quantity * newItem.pricePerUnit;
    
    inv->items[inv->count++] = newItem;
    saveToFile(inv);
    
    printf("\n✓ Item added successfully!\n");
    printf("Total Price: %.2f\n", newItem.totalPrice);
}

// Update existing item
void updateItem(Inventory *inv) {
    if(inv->count == 0) {
        printf("\nNo items in inventory!\n");
        return;
    }
    
    printf("\n========== UPDATE ITEM ==========\n");
    int id = getValidInt("Enter item ID to update: ");
    
    int found = -1;
    for(int i = 0; i < inv->count; i++) {
        if(inv->items[i].id == id) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        printf("\nItem with ID %d not found!\n", id);
        return;
    }
    
    Item *item = &inv->items[found];
    printf("\nCurrent Details:\n");
    printf("ID: %d | Name: %s | Category: %s\n", item->id, item->name, item->category);
    printf("Quantity: %d | Price/Unit: %.2f | Total: %.2f\n", 
           item->quantity, item->pricePerUnit, item->totalPrice);
    
    printf("\n--- Update Options ---\n");
    printf("1. Update Name\n");
    printf("2. Update Category\n");
    printf("3. Update Quantity\n");
    printf("4. Update Price per Unit\n");
    printf("5. Update All\n");
    
    int choice = getValidInt("Select field to update: ");
    
    switch(choice) {
        case 1:
            getValidString("Enter new name: ", item->name, MAX_NAME);
            break;
        case 2:
            getValidString("Enter new category: ", item->category, MAX_CATEGORY);
            break;
        case 3:
            item->quantity = getValidInt("Enter new quantity: ");
            item->totalPrice = item->quantity * item->pricePerUnit;
            break;
        case 4:
            item->pricePerUnit = getValidFloat("Enter new price per unit: ");
            item->totalPrice = item->quantity * item->pricePerUnit;
            break;
        case 5:
            getValidString("Enter new name: ", item->name, MAX_NAME);
            getValidString("Enter new category: ", item->category, MAX_CATEGORY);
            item->quantity = getValidInt("Enter new quantity: ");
            item->pricePerUnit = getValidFloat("Enter new price per unit: ");
            item->totalPrice = item->quantity * item->pricePerUnit;
            break;
        default:
            printf("\nInvalid choice!\n");
            return;
    }
    
    saveToFile(inv);
    printf("\n✓ Item updated successfully!\n");
}

// Delete item
void deleteItem(Inventory *inv) {
    if(inv->count == 0) {
        printf("\nNo items in inventory!\n");
        return;
    }
    
    printf("\n========== DELETE ITEM ==========\n");
    int id = getValidInt("Enter item ID to delete: ");
    
    int found = -1;
    for(int i = 0; i < inv->count; i++) {
        if(inv->items[i].id == id) {
            found = i;
            break;
        }
    }
    
    if(found == -1) {
        printf("\nItem with ID %d not found!\n", id);
        return;
    }
    
    printf("\nItem to delete:\n");
    printf("ID: %d | Name: %s | Category: %s\n", 
           inv->items[found].id, inv->items[found].name, inv->items[found].category);
    
    char confirm;
    printf("Are you sure you want to delete? (y/n): ");
    scanf(" %c", &confirm);
    clearInputBuffer();
    
    if(tolower(confirm) == 'y') {
        // Shift items to fill the gap
        for(int i = found; i < inv->count - 1; i++) {
            inv->items[i] = inv->items[i + 1];
        }
        inv->count--;
        saveToFile(inv);
        printf("\n✓ Item deleted successfully!\n");
    } else {
        printf("\nDeletion cancelled.\n");
    }
}

// View all items
void viewAllItems(Inventory *inv) {
    if(inv->count == 0) {
        printf("\nNo items in inventory!\n");
        return;
    }
    
    printf("\n========================================================================================================\n");
    printf("                                    INVENTORY LIST\n");
    printf("========================================================================================================\n");
    printf("%-5s %-25s %-20s %-10s %-12s %-12s\n", 
           "ID", "Name", "Category", "Quantity", "Price/Unit", "Total Price");
    printf("--------------------------------------------------------------------------------------------------------\n");
    
    float grandTotal = 0;
    for(int i = 0; i < inv->count; i++) {
        printf("%-5d %-25s %-20s %-10d %-12.2f %-12.2f\n",
               inv->items[i].id,
               inv->items[i].name,
               inv->items[i].category,
               inv->items[i].quantity,
               inv->items[i].pricePerUnit,
               inv->items[i].totalPrice);
        grandTotal += inv->items[i].totalPrice;
    }
    
    printf("========================================================================================================\n");
    printf("Total Items: %d | Grand Total Value: %.2f\n", inv->count, grandTotal);
    printf("========================================================================================================\n");
}

// Search by name
void searchByName(Inventory *inv) {
    if(inv->count == 0) {
        printf("\nNo items in inventory!\n");
        return;
    }
    
    printf("\n========== SEARCH BY NAME ==========\n");
    char searchName[MAX_NAME];
    getValidString("Enter item name to search: ", searchName, MAX_NAME);
    
    // Convert to lowercase for case-insensitive search
    for(int i = 0; searchName[i]; i++) {
        searchName[i] = tolower(searchName[i]);
    }
    
    int found = 0;
    printf("\n--- Search Results ---\n");
    
    for(int i = 0; i < inv->count; i++) {
        char itemName[MAX_NAME];
        strcpy(itemName, inv->items[i].name);
        for(int j = 0; itemName[j]; j++) {
            itemName[j] = tolower(itemName[j]);
        }
        
        if(strstr(itemName, searchName) != NULL) {
            if(!found) {
                printf("%-5s %-25s %-20s %-10s %-12s %-12s\n", 
                       "ID", "Name", "Category", "Quantity", "Price/Unit", "Total Price");
                printf("--------------------------------------------------------------------------------------------\n");
            }
            printf("%-5d %-25s %-20s %-10d %-12.2f %-12.2f\n",
                   inv->items[i].id,
                   inv->items[i].name,
                   inv->items[i].category,
                   inv->items[i].quantity,
                   inv->items[i].pricePerUnit,
                   inv->items[i].totalPrice);
            found++;
        }
    }
    
    if(found == 0) {
        printf("No items found matching '%s'\n", searchName);
    } else {
        printf("\nTotal matches: %d\n", found);
    }
}

// Search by category
void searchByCategory(Inventory *inv) {
    if(inv->count == 0) {
        printf("\nNo items in inventory!\n");
        return;
    }
    
    printf("\n========== SEARCH BY CATEGORY ==========\n");
    char searchCategory[MAX_CATEGORY];
    getValidString("Enter category to search: ", searchCategory, MAX_CATEGORY);
    
    // Convert to lowercase for case-insensitive search
    for(int i = 0; searchCategory[i]; i++) {
        searchCategory[i] = tolower(searchCategory[i]);
    }
    
    int found = 0;
    float categoryTotal = 0;
    printf("\n--- Search Results ---\n");
    
    for(int i = 0; i < inv->count; i++) {
        char itemCategory[MAX_CATEGORY];
        strcpy(itemCategory, inv->items[i].category);
        for(int j = 0; itemCategory[j]; j++) {
            itemCategory[j] = tolower(itemCategory[j]);
        }
        
        if(strstr(itemCategory, searchCategory) != NULL) {
            if(!found) {
                printf("%-5s %-25s %-20s %-10s %-12s %-12s\n", 
                       "ID", "Name", "Category", "Quantity", "Price/Unit", "Total Price");
                printf("--------------------------------------------------------------------------------------------\n");
            }
            printf("%-5d %-25s %-20s %-10d %-12.2f %-12.2f\n",
                   inv->items[i].id,
                   inv->items[i].name,
                   inv->items[i].category,
                   inv->items[i].quantity,
                   inv->items[i].pricePerUnit,
                   inv->items[i].totalPrice);
            categoryTotal += inv->items[i].totalPrice;
            found++;
        }
    }
    
    if(found == 0) {
        printf("No items found in category '%s'\n", searchCategory);
    } else {
        printf("\nTotal matches: %d | Category Total Value: %.2f\n", found, categoryTotal);
    }
}

// Display menu
void displayMenu() {
    printf("\n========================================\n");
    printf("              MAIN MENU\n");
    printf("========================================\n");
    printf("1. Add Item\n");
    printf("2. Update Item\n");
    printf("3. Delete Item\n");
    printf("4. View All Items\n");
    printf("5. Search by Name\n");
    printf("6. Search by Category\n");
    printf("7. Exit\n");
    printf("========================================\n");
}

// Clear input buffer
void clearInputBuffer() {
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

// Get valid integer input
int getValidInt(const char *prompt) {
    int value;
    int result;
    
    while(1) {
        printf("%s", prompt);
        result = scanf("%d", &value);
        clearInputBuffer();
        
        if(result == 1 && value >= 0) {
            return value;
        }
        printf("Invalid input! Please enter a positive number.\n");
    }
}

// Get valid float input
float getValidFloat(const char *prompt) {
    float value;
    int result;
    
    while(1) {
        printf("%s", prompt);
        result = scanf("%f", &value);
        clearInputBuffer();
        
        if(result == 1 && value >= 0) {
            return value;
        }
        printf("Invalid input! Please enter a positive number.\n");
    }
}

// Get valid string input
void getValidString(const char *prompt, char *str, int maxLen) {
    while(1) {
        printf("%s", prompt);
        if(fgets(str, maxLen, stdin) != NULL) {
            // Remove trailing newline
            str[strcspn(str, "\n")] = 0;
            
            // Check if string is not empty
            if(strlen(str) > 0) {
                return;
            }
        }
        printf("Invalid input! Please enter a non-empty string.\n");
    }
}