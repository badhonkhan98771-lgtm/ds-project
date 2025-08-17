#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 50

char products[MAX][50];     
int productCount = 0;

char removedStack[MAX][50];  
int stackTop = -1;

struct Node {               
    char item[50];
    struct Node *next;
};
struct Node *history = NULL;

int main() {
    int choice;
    char name[50];

    while(1) {
        printf("\n1.Add 2.Remove 3.Undo 4.Order 5.Products 6.History 0.Exit\nChoice: ");
        scanf("%d", &choice);
        getchar(); // remove leftover '\n'

        if(choice == 0) break;

        if(choice == 1 || choice == 2 || choice == 4) {
            printf("Enter name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0;
        }

        if(choice == 1) { // Add
            strcpy(products[productCount++], name);
            printf("Added: %s\n", name);
        }
        else if(choice == 2) { // Remove
            int found = 0;
            for(int i=0;i<productCount;i++) {
                if(strcmp(products[i], name)==0) {
                    strcpy(removedStack[++stackTop], name);
                    for(int j=i;j<productCount-1;j++)
                        strcpy(products[j], products[j+1]);
                    productCount--;
                    printf("Removed: %s\n", name);
                    found = 1;
                    break;
                }
            }
            if(!found) printf("Not found.\n");
        }
        else if(choice == 3) { // Undo Remove
            if(stackTop >= 0) {
                strcpy(products[productCount++], removedStack[stackTop--]);
                printf("Undo done.\n");
            } else printf("Nothing to undo.\n");
        }
        else if(choice == 4) { // Place Order
            int found = 0;
            for(int i=0;i<productCount;i++) {
                if(strcmp(products[i], name)==0) {
                    struct Node *node = malloc(sizeof(struct Node));
                    strcpy(node->item, name);
                    node->next = NULL;
                    if(!history) history = node;
                    else {
                        struct Node *t = history;
                        while(t->next) t=t->next;
                        t->next = node;
                    }
                    printf("Order placed: %s\n", name);
                    found = 1;
                    break;
                }
            }
            if(!found) printf("Product not found.\n");
        }
        else if(choice == 5) { // Show Products
            if(productCount == 0) printf("No products.\n");
            else {
                printf("Products: ");
                for(int i=0;i<productCount;i++) printf("%s ", products[i]);
                printf("\n");
            }
        }
        else if(choice == 6) { // Show History
            if(!history) printf("No orders.\n");
            else {
                printf("Order History:\n");
                struct Node *t = history;
                while(t) {
                    printf("%s\n", t->item);
                    t = t->next;
                }
            }
        }
        else printf("Invalid choice.\n");
    }
}