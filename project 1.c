#include <stdio.h>

struct product
 {
    int id;
    char name[20];
    int qty;
    float price;
    float total;
};

int main() 
{
    struct product p[5];
    FILE *fp;
    int i, searchId, found = 0;
    float bill = 0;

    // Input product details
    for(i = 0; i < 5; i++) {
        printf("\nEnter details of product %d\n", i+1);
        printf("Product ID: ");
        scanf("%d", &p[i].id);

        printf("Product Name: ");
        scanf("%s", p[i].name);

        printf("Quantity: ");
        scanf("%d", &p[i].qty);

        printf("Price: ");
        scanf("%f", &p[i].price);

        p[i].total = p[i].qty * p[i].price;
        
    }

    // Save to file
    fp = fopen("products.txt", "w");
    for(i = 0; i < 5; i++)
    {
        fprintf(fp, "%d %s %d %.2f %.2f\n",
                p[i].id, p[i].name, p[i].qty,
                p[i].price, p[i].total);
    }
    fclose(fp);

    // Read from file and display
    fp = fopen("products.txt", "r");
    printf("\nID\tName\tQty\tPrice\tTotal\n");
    printf("---------------------------------------\n");

    while(fscanf(fp, "%d %s %d %f %f",
                 &p[0].id, p[0].name, &p[0].qty,
                 &p[0].price, &p[0].total) != EOF) {

        printf("%d\t%s\t%d\t%.2f\t%.2f\n",
               p[0].id, p[0].name, p[0].qty,
               p[0].price, p[0].total);

        bill += p[0].total;
    }
    fclose(fp);

    printf("\nTotal Bill = %.2f\n", bill);

    // Search by Product ID
    printf("\nEnter Product ID to search: ");
    scanf("%d", &searchId);

    fp = fopen("products.txt", "r");
    while(fscanf(fp, "%d %s %d %f %f",
                 &p[0].id, p[0].name, &p[0].qty,
                 &p[0].price, &p[0].total) != EOF)
    {

        if(p[0].id == searchId)
         {
            printf("\nProduct Found!");
            printf("\nID: %d\nName: %s\nQty: %d\nPrice: %.2f\nTotal: %.2f\n",
                   p[0].id, p[0].name, p[0].qty,
                   p[0].price, p[0].total);
            found = 1;
            break;
        }
    }
    fclose(fp);

    if(found==0)
        printf("\nProduct not found!");

    return 0;
}