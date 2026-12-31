#include <stdio.h>
#include <stdlib.h>
#include "db_connect.h"
#include "products.h"

int main()
{
    int choice;

    connectDB();

    do
    {
        printf("\n========================================================================\n");
        printf("                   PRODUCT INVENTORY                                    \n");
        printf("========================================================================\n");

        printf("1. Add Product\n");
        printf("2. View All Products\n");
        printf("3. Search Product\n");
        printf("4. Update Product\n");
        printf("5. Delete Product\n");
        printf("0. Exit\n");

        printf("====================================\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            printf("Invalid input! Enter a number.\n");
            continue;
        }

        /* Remove newline left by scanf */
        getchar();

        switch (choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                viewProducts();
                break;

            case 3:
                searchProduct();
                break;

            case 4:
                updateProduct();
                break;

            case 5:
                deleteProduct();
                break;

            case 0:
                printf("\nExiting Product Management...\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    closeDB();

    return 0;
}
