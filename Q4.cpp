#include <stdio.h>
#include <string.h>

struct bookinfo {
    int bookid;
    int bookpopularity;
    int lastused;
};

int main() {
    
    int bookscapacity;
    int q;
    
    printf("Enter the books capacity and number of operations(q):\n");
    scanf("%d %d", &bookscapacity, &q);
    
    struct bookinfo shelf[100];
    
    int bookscount = 0;
    int timestamp = 0;
    
    while (q--) {
        char operationtoperf[10];
        printf("Enter the operation to perform:\n");
        scanf("%s", operationtoperf);
        
        if (strcmp(operationtoperf, "ADD") == 0) {
            int x, y;
            printf("Enter x and y:\n");
            scanf("%d %d", &x, &y);
            
            int found = -1;
            for (int i = 0; i < bookscount; i++) {
                if (shelf[i].bookid == x) {
                    found = i;
                    break;
                }
            }
            
            if (found != -1) {
                shelf[found].bookpopularity = y;
                shelf[found].lastused = timestamp++;
            } else {
                if (bookscount < bookscapacity) {
                    shelf[bookscount].bookid = x;
                    shelf[bookscount].bookpopularity = y;
                    shelf[bookscount].lastused = timestamp++;
                    bookscount++;
                } else {
                    int lastusedcounter = 0;
                    for (int i = 1; i < bookscount; i++) {
                        if (shelf[i].lastused < shelf[lastusedcounter].lastused) {
                            lastusedcounter = i;
                        }
                    }
                    shelf[lastusedcounter].bookid = x;
                    shelf[lastusedcounter].bookpopularity = y;
                    shelf[lastusedcounter].lastused = timestamp++;
                }
            }
        }
        else if (strcmp(operationtoperf, "ACCESS") == 0) {
            int x;
            printf("Enter x please:\n");
            scanf("%d", &x);
            
            int found = -1;
            for (int i = 0; i < bookscount; i++) {
                if (shelf[i].bookid == x) {
                    found = i;
                    break;
                }
            }
            
            if (found != -1) {
                printf("%d\n", shelf[found].bookpopularity);
                shelf[found].lastused = timestamp++;
            } else {
                printf("-1\n");
            }
        }
    }
    
    return 0;
}

