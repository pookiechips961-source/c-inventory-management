#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define HEADER "-------------- Fast Food Inventory ---------------"
#define MAX_ITEMS 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    int price;
} Product;

Product inventory[MAX_ITEMS];
int i = 0;

void clear_input() 
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void load() 
{
    FILE *fp = fopen("inventory.csv", "r");
    if (!fp) 
    {
        printf("\n\nERROR: Cannot find \"inventory.csv\".");
        return;
    }

    i = 0;
    char line[100];

    while (i < MAX_ITEMS && fgets(line, sizeof(line), fp)) 
    {
        if (sscanf(line, "%49[^,],%d,%d", inventory[i].name, &inventory[i].quantity, &inventory[i].price) == 3) 
        {
            inventory[i].id = i + 101;
            i++;
        }
    }

    fclose(fp);
}

void display(int id) 
{
    system("clear");
    printf("\n%s\n\n\n", HEADER);
    printf("|-----|----------------------|----------|---------|\n");
    printf("| %-3s | %-20s | %-8s | %-7s |\n", "ID", "NAME", "QTY", "PRICE");
    printf("|-----|----------------------|----------|---------|\n");

    int total_inventory_value = 0;
    int found = 0;

    for (int j = 0; j < i; j++) 
    {
        total_inventory_value += (long)inventory[j].quantity * inventory[j].price;

        if (id == -1 || inventory[j].id == id) 
        {
            printf("| %-3d | %-20s | %-8d | ₹%-6d |\n", inventory[j].id, inventory[j].name, inventory[j].quantity, inventory[j].price);
            found = 1;
            if (id != -1) 
            {
                printf("|-----|----------------------|----------|---------|\n");
                printf("\nTOTAL STOCK VALUE: ₹%d\n", inventory[j].quantity*inventory[j].price);
                break;
            }

            printf("|-----|----------------------|----------|---------|\n");
        }
    }

    if (!found && id != -1) 
    {
        display(-1);
        printf("\nPRODUCT ID: %d NOT FOUND.\n", id);
        
    } 
    
    else if (id == -1) 
    {
        printf("\nTOTAL STOCK VALUE: ₹%d\n", total_inventory_value);
    }
}

void add() 
{
    int qty, price;
    char name[50];

    printf("Enter Name: "); 
    clear_input();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
    printf("Enter Qty: "); 
    scanf("%d", &qty);
    printf("Enter Price (Rupees): "); 
    scanf("%d", &price);
    clear_input();

    FILE *fp = fopen("inventory.csv", "a");
    if (fp) 
    {
        fprintf(fp, "%s,%d,%d\n", name, qty, price);
        fclose(fp);
    }

    load(); 
    display(-1);
}

void update() 
{
    int id, change;

    printf("\nEnter Product ID to update: ");
    if (scanf("%d", &id) != 1) 
    { 
        clear_input(); 
        return;
    }
    
    printf("Enter change in quantity: ");
    scanf("%d", &change);
    
    clear_input();

    for (int j = 0; j < i; j++) 
    {
        if (inventory[j].id == id) 
        {
            inventory[j].quantity += change;

            FILE *fp = fopen("inventory.csv", "w");
            
            for (int k = 0; k < i; k++)
            {
                if (!inventory[k].quantity)
                {
                    fprintf(fp, "");
                    continue;
                }
                
                fprintf(fp, "%s,%d,%d\n", inventory[k].name, inventory[k].quantity, inventory[k].price);
            }

            fclose(fp);
            load();
            display(-1);
            return;
        }
    }

    printf("Product ID %d not found.\n", id);
}

int main() 
{
    char choice;
    int searchId;
    load();

    printf("\n%s\n", HEADER);

    do {
        printf("\n(S)how All \\ (A)dd \\ (U)pdate \\ (F)ind \\ (Q)uit : ");
        if (scanf(" %c", &choice) != 1) break;

        choice = tolower(choice);
        switch (choice) 
        {
            case ('s'): 
                display(-1); 
                break;

            case 'a': 
                add(); 
                break;
                
            case 'u': 
                update(); 
                break;

            case 'f':
                printf("\nEnter ID to search: ");
                scanf("%d", &searchId);
                display(searchId);
                break;

            case 'q': 
                printf("Quitting Now...\n");
                break;

            default: 
                printf("\nInvalid input.\n"); 
                break;
        }
    } while (choice != 'q');

    return 0;
}