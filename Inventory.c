#include <stdio.h>
#include <string.h>
#include <ctype.h>

char prodNames[40][35];
float prodPrices[40];
int count = 0;

// Case-insensitive string comparison
int compareNames(char a[], char b[])
{
    int i = 0;

    while (a[i] && b[i])
    {
        if (tolower((unsigned char)a[i]) !=
            tolower((unsigned char)b[i]))
            return 0;

        i++;
    }

    return a[i] == b[i];
}

int main()
{
    int i, choice, found;
    char searchName[35];
    float newPrice;

    do
    {
        printf("\n--- Product Price Management ---\n");
        printf("1. Add Products\n");
        printf("2. Display Price List\n");
        printf("3. Search and Update Price\n");
        printf("4. Highest and Lowest Price\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                if (count >= 40)
                {
                    printf("Product list is full!\n");
                    break;
                }

                printf("Enter number of products: ");
                scanf("%d", &i);

                if (i <= 0 || i > 40 - count)
                {
                    printf("Invalid number of products!\n");
                    break;
                }

                while (i--)
                {
                    printf("Enter product name: ");
                    scanf(" %34[^\n]", prodNames[count]);

                    do
                    {
                        printf("Enter price: ");
                        scanf("%f", &prodPrices[count]);

                        if (prodPrices[count] < 0)
                            printf("Negative price not allowed!\n");

                    } while (prodPrices[count] < 0);

                    count++;
                }
                break;

            case 2:
                if (count == 0)
                {
                    printf("No products available!\n");
                    break;
                }

                printf("\nProduct Name\tPrice\n");

                for (i = 0; i < count; i++)
                {
                    printf("%s\t\t%.2f\n",
                           prodNames[i], prodPrices[i]);
                }
                break;

            case 3:
                printf("Enter product name to search: ");
                scanf(" %34[^\n]", searchName);

                found = 0;

                for (i = 0; i < count; i++)
                {
                    if (compareNames(prodNames[i], searchName))
                    {
                        found = 1;

                        do
                        {
                            printf("Enter new price: ");
                            scanf("%f", &newPrice);

                            if (newPrice < 0)
                                printf("Invalid price!\n");

                        } while (newPrice < 0);

                        prodPrices[i] = newPrice;

                        printf("Price updated successfully!\n");
                    }
                }

                if (!found)
                    printf("Product not found!\n");

                break;

            case 4:
                if (count == 0)
                {
                    printf("No products available!\n");
                    break;
                }

                {
                    float max = prodPrices[0];
                    float min = prodPrices[0];

                    for (i = 1; i < count; i++)
                    {
                        if (prodPrices[i] > max)
                            max = prodPrices[i];

                        if (prodPrices[i] < min)
                            min = prodPrices[i];
                    }

                    printf("\nMost Expensive Products:\n");

                    for (i = 0; i < count; i++)
                    {
                        if (prodPrices[i] == max)
                            printf("%s - %.2f\n",
                                   prodNames[i], prodPrices[i]);
                    }

                    printf("\nCheapest Products:\n");

                    for (i = 0; i < count; i++)
                    {
                        if (prodPrices[i] == min)
                            printf("%s - %.2f\n",
                                   prodNames[i], prodPrices[i]);
                    }
                }
                break;

            case 5:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 5);

    return 0;
}
