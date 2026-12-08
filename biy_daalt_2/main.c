#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "data/products.txt"

typedef struct {
    int code;
    char name[50];
    char category[30];
    double price;
    int quantity;
} Product;

void loadProducts(Product products[], int *count);
void saveProducts(Product products[], int count);
void addProduct(Product products[], int *count);
void showProducts(Product products[], int count);
void searchProduct(Product products[], int count);
void sortByPrice(Product products[], int count);
void editProduct(Product products[], int count);
void showLowStock(Product products[], int count);
int totalQuantity(Product products[], int count);
int readInt(const char message[]);
double readDouble(const char message[]);

int readInt(const char message[]) {
    char line[100], *end;
    long value;
    while (1) {
        printf("%s", message);
        if (!fgets(line, sizeof(line), stdin)) return 0;
        value = strtol(line, &end, 10);
        if (end != line && (*end == '\n' || *end == '\0') &&
            value >= 0 && value <= 1000000000L) return (int)value;
        printf("Buruu orolt! Buhel eyreg too oruulna uu.\n");
    }
}

double readDouble(const char message[]) {
    char line[100], *end;
    double value;
    while (1) {
        printf("%s", message);
        if (!fgets(line, sizeof(line), stdin)) return 0;
        value = strtod(line, &end);
        if (end != line && (*end == '\n' || *end == '\0') && value >= 0)
            return value;
        printf("Buruu orolt! Eyreg too oruulna uu.\n");
    }
}

void loadProducts(Product products[], int *count) {
    FILE *fp = fopen(FILE_NAME, "r");
    *count = 0;
    if (fp == NULL) return;

    while (*count < MAX &&
           fscanf(fp, "%d %49s %29s %lf %d",
                  &products[*count].code,
                  products[*count].name,
                  products[*count].category,
                  &products[*count].price,
                  &products[*count].quantity) == 5) {
        (*count)++;
    }
    fclose(fp);
}

void saveProducts(Product products[], int count) {
    FILE *fp = fopen(FILE_NAME, "w");
    int i;
    if (fp == NULL) {
        printf("File neeh bolomjgui baina.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s %.2f %d\n",
                products[i].code, products[i].name,
                products[i].category, products[i].price,
                products[i].quantity);
    }
    fclose(fp);
}

void addProduct(Product products[], int *count) {
    int i;
    if (*count >= MAX) {
        printf("Aguulah duursen baina.\n");
        return;
    }

    Product p;
    p.code = readInt("Baraanii code: ");
    for (i = 0; i < *count; i++) {
        if (products[i].code == p.code) {
            printf("Iim code burtgeltei baina.\n");
            return;
        }
    }

    printf("Ner (zai avahgui): ");
    if (scanf("%49s", p.name) != 1) {
        while (getchar() != '\n');
        printf("Buruu ner.\n");
        return;
    }
    printf("Angilal (zai avahgui): ");
    if (scanf("%29s", p.category) != 1) {
        while (getchar() != '\n');
        printf("Buruu angilal.\n");
        return;
    }
    while (getchar() != '\n');

    p.price = readDouble("Une: ");
    p.quantity = readInt("Too shirheg: ");
    products[*count] = p;
    (*count)++;
    printf("Baraa amjilttai nemegdlee.\n");
}

void showProducts(Product products[], int count) {
    int i;
    if (count == 0) {
        printf("Burtgeltei baraa alga.\n");
        return;
    }
    printf("\n%-8s %-18s %-15s %-10s %-8s\n",
           "Code", "Ner", "Angilal", "Une", "Too");
    for (i = 0; i < count; i++) {
        printf("%-8d %-18s %-15s %-10.2f %-8d\n",
               products[i].code, products[i].name,
               products[i].category, products[i].price,
               products[i].quantity);
    }
}

void searchProduct(Product products[], int count) {
    int code, i;
    code = readInt("Haiх baraanii code: ");
    for (i = 0; i < count; i++) {
        if (products[i].code == code) {
            printf("Oldloo: %d %s %s %.2f tugrug, too: %d\n",
                   products[i].code, products[i].name,
                   products[i].category, products[i].price,
                   products[i].quantity);
            return;
        }
    }
    printf("Iim code-toi baraa oldsongui.\n");
}

void sortByPrice(Product products[], int count) {
    int i, j;
    Product temp;
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (products[j].price > products[j + 1].price) {
                temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
        }
    }
    printf("Baraag uneer usuh daraallaar eremblelee.\n");
}

void editProduct(Product products[], int count) {
    int code, i;
    code = readInt("Zasah baraanii code: ");
    for (i = 0; i < count; i++) {
        if (products[i].code == code) {
            printf("Shine ner (zai avahgui): ");
            if (scanf("%49s", products[i].name) != 1) {
                while (getchar() != '\n');
                printf("Buruu ner.\n");
                return;
            }
            printf("Shine angilal (zai avahgui): ");
            if (scanf("%29s", products[i].category) != 1) {
                while (getchar() != '\n');
                printf("Buruu angilal.\n");
                return;
            }
            while (getchar() != '\n');
            products[i].price = readDouble("Shine une: ");
            products[i].quantity = readInt("Shine too shirheg: ");
            printf("Medeelel shinechlegdlee.\n");
            return;
        }
    }
    printf("Baraa oldsongui.\n");
}

void showLowStock(Product products[], int count) {
    int i, found = 0;
    printf("5-aas baga uldegdeltei baraa:\n");
    for (i = 0; i < count; i++) {
        if (products[i].quantity < 5) {
            printf("%d - %s: %d shirheg\n",
                   products[i].code, products[i].name,
                   products[i].quantity);
            found = 1;
        }
    }
    if (!found) printf("Baga uldegdeltei baraa alga.\n");
}

int totalQuantity(Product products[], int count) {
    if (count == 0) return 0;
    return products[count - 1].quantity +
           totalQuantity(products, count - 1);
}

int main(void) {
    Product products[MAX];
    int count, choice;
    loadProducts(products, &count);
    do {
        printf("\n=== AGUULAHIIN BURTGEL ===\n");
        printf("1. Baraa nemэх\n2. Buh baraa harah\n3. Code-oор haih\n");
        printf("4. Uneer erembleh\n5. Baraa zasah\n6. Baga uldegdel\n");
        printf("7. Niit too shirheg\n0. Hadgalaad garah\n");
        choice = readInt("Songolt: ");
        switch (choice) {
            case 1: addProduct(products, &count); break;
            case 2: showProducts(products, count); break;
            case 3: searchProduct(products, count); break;
            case 4: sortByPrice(products, count); showProducts(products, count); break;
            case 5: editProduct(products, count); break;
            case 6: showLowStock(products, count); break;
            case 7: printf("Niit baraa: %d shirheg\n", totalQuantity(products, count)); break;
            case 0: saveProducts(products, count); printf("Hadgalaad garlaa.\n"); break;
            default: printf("Buruu songolt! 0-7 hoorond songono uu.\n");
        }
    } while (choice != 0);
    return 0;
}
