
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#include "db_connect.h"
#include "products.h"

/* Function to read a string */
void readString(char str[], int size)
{
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

/* Function to read an integer */
int readInteger(char message[])
{
    char input[50];
    char *end;
    long value;

    while (1)
    {
        printf("%s", message);
        readString(input, sizeof(input));

        value = strtol(input, &end, 10);

        if (end != input && *end == '\0')
            return (int)value;

        printf("Invalid input! Enter an integer.\n");
    }
}

/* Function to read a positive or non-negative price */
float readPrice(char message[])
{
    char input[50];
    char *end;
    float value;

    while (1)
    {
        printf("%s", message);
        readString(input, sizeof(input));

        value = strtof(input, &end);

        if (end != input && *end == '\0' && value >= 0)
            return value;

        printf("Invalid price! Enter a non-negative number.\n");
    }
}

/* Function to check whether product details are valid */
int validateProductDetails(char name[], char category[],
                           float purchasePrice, float sellingPrice,
                           int quantity, int reorderLevel,
                           int supplierID)
{
    if (strlen(name) == 0 || strlen(category) == 0)
    {
        printf("Product name and category cannot be empty!\n");
        return 0;
    }

    if (purchasePrice < 0 || sellingPrice < 0 ||
        quantity < 0 || reorderLevel < 0 || supplierID <= 0)
    {
        printf("Invalid product details!\n");
        return 0;
    }

    return 1;
}

/* Function to display product records */
void displayProducts(MYSQL_RES *result)
{
    MYSQL_ROW row;

    printf("\n");
    printf("--------------------------------------------------------------------------\n");
    printf("%-8s %-20s %-15s %-10s %-10s %-8s %-8s %-8s\n",
           "ID", "Name", "Category", "Buy Price",
           "Sell Price", "Qty", "Reorder", "Supplier");
    printf("--------------------------------------------------------------------------\n");

    while ((row = mysql_fetch_row(result)))
    {
        printf("%-8s %-20s %-15s %-10s %-10s %-8s %-8s %-8s\n",
               row[0] ? row[0] : "",
               row[1] ? row[1] : "",
               row[2] ? row[2] : "",
               row[3] ? row[3] : "",
               row[4] ? row[4] : "",
               row[5] ? row[5] : "",
               row[6] ? row[6] : "",
               row[7] ? row[7] : "");
    }

    printf("--------------------------------------------------------------------------\n");
}

/* 1. ADD PRODUCT */
void addProduct()
{
    char name[100], category[50];
    char escapedName[201], escapedCategory[101];
    char query[1000];

    float purchasePrice, sellingPrice;
    int quantity, reorderLevel, supplierID;

    printf("\n========== ADD PRODUCT ==========\n");

    printf("Enter product name: ");
    readString(name, sizeof(name));

    printf("Enter category: ");
    readString(category, sizeof(category));

    purchasePrice = readPrice("Enter purchase price: ");
    sellingPrice = readPrice("Enter selling price: ");

    quantity = readInteger("Enter quantity: ");
    reorderLevel = readInteger("Enter reorder level: ");
    supplierID = readInteger("Enter supplier ID: ");

    if (!validateProductDetails(name, category, purchasePrice,
                                sellingPrice, quantity,
                                reorderLevel, supplierID))
        return;

    mysql_real_escape_string(conn, escapedName, name, strlen(name));
    mysql_real_escape_string(conn, escapedCategory, category,
                             strlen(category));

    snprintf(query, sizeof(query),
        "INSERT INTO products "
        "(product_name, category, purchase_price, selling_price, "
        "quantity, reorder_level, supplier_id) "
        "VALUES ('%s', '%s', %.2f, %.2f, %d, %d, %d)",
        escapedName, escapedCategory, purchasePrice,
        sellingPrice, quantity, reorderLevel, supplierID);

    if (mysql_query(conn, query) == 0)
    {
        printf("\nProduct added successfully!\n");
        printf("Generated Product ID: %llu\n",
               mysql_insert_id(conn));
    }
    else
    {
        printf("\nError adding product: %s\n", mysql_error(conn));
    }
}

/* 2. VIEW ALL PRODUCTS */
void viewProducts()
{
    MYSQL_RES *result;

    printf("\n========== ALL PRODUCTS ==========\n");

    if (mysql_query(conn, "SELECT * FROM products") != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve products: %s\n", mysql_error(conn));
        return;
    }

    if (mysql_num_rows(result) == 0)
    {
        printf("No products found!\n");
    }
    else
    {
        displayProducts(result);
    }

    mysql_free_result(result);
}

/* 3. SEARCH PRODUCT */
void searchProduct()
{
    int choice, productID;
    char name[100], escapedName[201];
    char query[500];

    MYSQL_RES *result;

    printf("\n========== SEARCH PRODUCT ==========\n");
    printf("1. Search by Product ID\n");
    printf("2. Search by Product Name\n");

    choice = readInteger("Enter choice: ");

    if (choice == 1)
    {
        productID = readInteger("Enter Product ID: ");

        if (productID <= 0)
        {
            printf("Invalid Product ID!\n");
            return;
        }

        snprintf(query, sizeof(query),
                 "SELECT * FROM products WHERE product_id = %d",
                 productID);
    }
    else if (choice == 2)
    {
        printf("Enter Product Name: ");
        readString(name, sizeof(name));

        if (strlen(name) == 0)
        {
            printf("Product name cannot be empty!\n");
            return;
        }

        mysql_real_escape_string(conn, escapedName, name,
                                 strlen(name));

        snprintf(query, sizeof(query),
                 "SELECT * FROM products WHERE product_name LIKE '%%%s%%'",
                 escapedName);
    }
    else
    {
        printf("Invalid choice!\n");
        return;
    }

    if (mysql_query(conn, query) != 0)
    {
        printf("Search error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve results: %s\n", mysql_error(conn));
        return;
    }

    if (mysql_num_rows(result) == 0)
    {
        printf("\nProduct not found!\n");
    }
    else
    {
        displayProducts(result);
    }

    mysql_free_result(result);
}

/* 4. UPDATE PRODUCT */
void updateProduct()
{
    int productID, quantity, reorderLevel, supplierID;
    float purchasePrice, sellingPrice;

    char name[100], category[50];
    char escapedName[201], escapedCategory[101];
    char query[1000];

    printf("\n========== UPDATE PRODUCT ==========\n");

    productID = readInteger("Enter Product ID to update: ");

    if (productID <= 0)
    {
        printf("Invalid Product ID!\n");
        return;
    }

    printf("Enter new product name: ");
    readString(name, sizeof(name));

    printf("Enter new category: ");
    readString(category, sizeof(category));

    purchasePrice = readPrice("Enter new purchase price: ");
    sellingPrice = readPrice("Enter new selling price: ");

    quantity = readInteger("Enter new quantity: ");
    reorderLevel = readInteger("Enter new reorder level: ");
    supplierID = readInteger("Enter new supplier ID: ");

    if (!validateProductDetails(name, category, purchasePrice,
                                sellingPrice, quantity,
                                reorderLevel, supplierID))
        return;

    mysql_real_escape_string(conn, escapedName, name, strlen(name));
    mysql_real_escape_string(conn, escapedCategory, category,
                             strlen(category));

    snprintf(query, sizeof(query),
        "UPDATE products SET "
        "product_name='%s', category='%s', "
        "purchase_price=%.2f, selling_price=%.2f, "
        "quantity=%d, reorder_level=%d, supplier_id=%d "
        "WHERE product_id=%d",
        escapedName, escapedCategory,
        purchasePrice, sellingPrice,
        quantity, reorderLevel, supplierID, productID);

    if (mysql_query(conn, query) == 0)
    {
        if (mysql_affected_rows(conn) > 0)
            printf("\nProduct updated successfully!\n");
        else
            printf("\nNo product updated. Check the ID or whether the values changed.\n");
    }
    else
    {
        printf("\nUpdate error: %s\n", mysql_error(conn));
    }
}

/* 5. DELETE PRODUCT */
void deleteProduct()
{
    int productID;
    char query[300];

    printf("\n========== DELETE PRODUCT ==========\n");

    productID = readInteger("Enter Product ID to delete: ");

    if (productID <= 0)
    {
        printf("Invalid Product ID!\n");
        return;
    }

    snprintf(query, sizeof(query),
             "DELETE FROM products WHERE product_id = %d",
             productID);

    if (mysql_query(conn, query) == 0)
    {
        if (mysql_affected_rows(conn) > 0)
            printf("\nProduct deleted successfully!\n");
        else
            printf("\nProduct ID not found!\n");
    }
    else
    {
        printf("\nDelete error: %s\n", mysql_error(conn));
        printf("The product may be referenced by purchase or sales records.\n");
    }
}
