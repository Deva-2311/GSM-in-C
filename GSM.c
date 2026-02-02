#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===================== STRUCTURE ===================== */

typedef struct Product
{
    int id;
    char name[50];
    char category[30];
    int price;
    int quantity;
    char expiry_date[15];
    struct Product *next;
    struct Product *prev;
} Product;

Product *head = NULL;

/* ===================== VALIDATION ===================== */

int isValidDate(char *date)
{
    if (strlen(date) != 10 || date[2] != '/' || date[5] != '/')
        return 0;

    for (int i = 0; i < 10; i++)
    {
        if (i != 2 && i != 5 && !isdigit(date[i]))
            return 0;
    }
    return 1;
}

int isValidNameOrCategory(char *str)
{
    for (int i = 0; str[i]; i++)
        if (isalpha(str[i]))
            return 1;
    return 0;
}

int productExists(int id)
{
    Product *temp = head;
    while (temp)
    {
        if (temp->id == id)
            return 1;
        temp = temp->next;
    }
    return 0;
}

/* ===================== FILE HANDLING ===================== */

void saveToFile()
{
    FILE *fp = fopen("products.txt", "w");
    if (!fp)
    {
        printf("Error: Could not open products.txt for writing.\n");
        return;
    }

    Product *temp = head;
    while (temp)
    {
        fprintf(fp, "%d|%s|%s|%d|%d|%s\n", temp->id, temp->name, temp->category, temp->price,
                temp->quantity, temp->expiry_date);
        temp = temp->next;
    }
    fclose(fp);
}

void loadFromFile()
{
    FILE *fp = fopen("products.txt", "r");
    if (!fp)
    {
        printf("No existing product file found. Starting fresh.\n");
        return;
    }

    int id, price, quantity;
    char name[50], category[30], expiry_date[15];

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%d|%d|%14[^\n]\n", &id, name, category, &price, &quantity,
                  expiry_date) == 6)
    {

        Product *newProduct = malloc(sizeof(Product));
        newProduct->id = id;
        strcpy(newProduct->name, name);
        strcpy(newProduct->category, category);
        newProduct->price = price;
        newProduct->quantity = quantity;
        strcpy(newProduct->expiry_date, expiry_date);

        newProduct->prev = NULL;
        newProduct->next = head;
        if (head)
            head->prev = newProduct;
        head = newProduct;
    }
    fclose(fp);
}

/* ===================== CORE FUNCTIONS ===================== */

void addProduct(int id, char name[], char category[], int price, int quantity, char expiry_date[])
{
    Product *newProduct = malloc(sizeof(Product));

    newProduct->id = id;
    strcpy(newProduct->name, name);
    strcpy(newProduct->category, category);
    newProduct->price = price;
    newProduct->quantity = quantity;
    strcpy(newProduct->expiry_date, expiry_date);

    newProduct->prev = NULL;
    newProduct->next = head;

    if (head)
        head->prev = newProduct;

    head = newProduct;
    saveToFile();

    printf("Product added successfully!\n");
}

void displayProducts()
{
    if (!head)
    {
        printf("No products in stock.\n");
        return;
    }

    printf("\n%-5s %-20s %-15s %-8s %-10s %-12s\n", "ID", "Name", "Category", "Price", "Quantity",
           "Expiry");
    printf("---------------------------------------------------------------\n");

    Product *temp = head;
    while (temp)
    {
        printf("%-5d %-20s %-15s %-8d %-10d %-12s\n", temp->id, temp->name, temp->category,
               temp->price, temp->quantity, temp->expiry_date);
        temp = temp->next;
    }
}

void searchProduct(int id)
{
    Product *temp = head;
    while (temp)
    {
        if (temp->id == id)
        {
            printf("\nProduct Found:\n");
            printf("Name: %s\nCategory: %s\nPrice: %d\nQuantity: %d\nExpiry: %s\n", temp->name,
                   temp->category, temp->price, temp->quantity, temp->expiry_date);
            return;
        }
        temp = temp->next;
    }
    printf("Product not found.\n");
}

void updateProduct(int id)
{
    Product *temp = head;
    while (temp)
    {
        if (temp->id == id)
        {
            getchar();

            char input[50];

            printf("Enter new name (Enter to keep same): ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = 0;
            if (strlen(input) && isValidNameOrCategory(input))
                strcpy(temp->name, input);

            printf("Enter new category (Enter to keep same): ");
            fgets(input, sizeof(input), stdin);
            input[strcspn(input, "\n")] = 0;
            if (strlen(input) && isValidNameOrCategory(input))
                strcpy(temp->category, input);

            printf("Enter new price (0 to keep same): ");
            int price;
            scanf("%d", &price);
            if (price > 0)
                temp->price = price;

            printf("Enter new quantity (0 to keep same): ");
            int qty;
            scanf("%d", &qty);
            if (qty >= 0)
                temp->quantity = qty;

            printf("Enter new expiry date (0 to keep same): ");
            char expiry_date[15];
            scanf("%s", expiry_date);
            if (strcmp(expiry_date, "0") != 0 && isValidDate(expiry_date))
                strcpy(temp->expiry_date, expiry_date);

            saveToFile();
            printf("Product updated successfully!\n");
            return;
        }
        temp = temp->next;
    }
    printf("Product not found.\n");
}

void deleteProduct(int id)
{
    Product *temp = head;
    while (temp && temp->id != id)
        temp = temp->next;

    if (!temp)
    {
        printf("Product not found.\n");
        return;
    }

    if (temp->prev)
        temp->prev->next = temp->next;
    else
        head = temp->next;

    if (temp->next)
        temp->next->prev = temp->prev;

    free(temp);
    saveToFile();
    printf("Product deleted successfully!\n");
}

void freeMemory()
{
    while (head)
    {
        Product *temp = head;
        head = head->next;
        free(temp);
    }
}

/* ===================== MAIN ===================== */

int main()
{
    int choice, id, price, quantity;
    char name[50], category[30], expiry_date[15];

    loadFromFile();

    while (1)
    {
        printf("\nGrocery Store Stock Management\n");
        printf("1. Add Product\n2. Display Products\n3. Search Product\n");
        printf("4. Update Product\n5. Delete Product\n6. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n')
                ;
            continue;
        }

        switch (choice)
        {
            case 1:
            {
                int n;
                printf("How many products do you want to add? ");
                scanf("%d", &n);

                for (int i = 0; i < n; i++)
                {
                    getchar(); // clear newline

                    printf("\n--- Product %d ---\n", i + 1);

                    printf("Enter Product ID: ");
                    scanf("%d", &id);
                    if (productExists(id))
                    {
                        printf("Product ID already exists. Try again.\n");
                        i--;
                        continue;
                    }

                    getchar(); // clear newline

                    printf("Enter Name: ");
                    fgets(name, sizeof(name), stdin);
                    name[strcspn(name, "\n")] = '\0';
                    if (!isValidNameOrCategory(name))
                    {
                        printf("Invalid name. Try again.\n");
                        i--;
                        continue;
                    }

                    printf("Enter Category: ");
                    fgets(category, sizeof(category), stdin);
                    category[strcspn(category, "\n")] = '\0';
                    if (!isValidNameOrCategory(category))
                    {
                        printf("Invalid category. Try again.\n");
                        i--;
                        continue;
                    }

                    printf("Enter Price: ");
                    scanf("%d", &price);
                    if (price <= 0)
                    {
                        printf("Price must be greater than 0. Try again.\n");
                        i--;
                        continue;
                    }

                    printf("Enter Quantity: ");
                    scanf("%d", &quantity);
                    if (quantity < 0)
                    {
                        printf("Quantity cannot be negative. Try again.\n");
                        i--;
                        continue;
                    }

                    printf("Enter Expiry Date (DD/MM/YYYY): ");
                    scanf("%s", expiry_date);
                    if (!isValidDate(expiry_date))
                    {
                        printf("Invalid date format. Try again.\n");
                        i--;
                        continue;
                    }

                    addProduct(id, name, category, price, quantity, expiry_date);
                }
                break;
            }

            case 2:
                displayProducts();
                break;

            case 3:
                printf("Enter ID: ");
                scanf("%d", &id);
                searchProduct(id);
                break;

            case 4:
                printf("Enter ID to update: ");
                scanf("%d", &id);
                updateProduct(id);
                break;

            case 5:
                printf("Enter ID to delete: ");
                scanf("%d", &id);
                deleteProduct(id);
                break;

            case 6:
                freeMemory();
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }
}
