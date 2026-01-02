#include <stdio.h>

#define MAX 1000
struct Book {
 int id;
 int popularity;
 int lastAccess;
};
int findBook(struct Book shelf[], int size, int id) {
 for (int i = 0; i < size; i++) {
 if (shelf[i].id == id)
 return i;
 }
 return -1;
}
int findLRU(struct Book shelf[], int size) {
 if (size == 0) return 0; 
 int minIndex = 0;
  for (int i = 1; i < size; i++) {
 if (shelf[i].lastAccess < shelf[minIndex].lastAccess) {
 minIndex = i;
 }
 }
 return minIndex;
}
int main() {
 int capacity, Q;
 scanf("%d %d", &capacity, &Q);
 struct Book shelf[MAX];

  int count = 0;
 int timer = 0;
 for (int i = 0; i < Q; i++) {
    char command[10];
    scanf("%s", command);
    if (command[0] == 'A' && command[1] == 'D') {  
      int x, y;
      scanf("%d %d", &x, &y);
      int index = findBook(shelf, count, x);
      timer++;
      if (index != -1) {
        shelf[index].popularity = y;
        shelf[index].lastAccess = timer;
      } else {
        if (count < capacity && capacity > 0) {
          shelf[count].id = x;
          shelf[count].popularity = y;
          shelf[count].lastAccess = timer;
          count++;
        } else if (count > 0) {
          int lruIndex = findLRU(shelf, count);
          shelf[lruIndex].id = x;
          shelf[lruIndex].popularity = y;
          shelf[lruIndex].lastAccess = timer;
        }
      }
    } else if (command[0] == 'A' && command[1] == 'C') { 
      int x;
      scanf("%d", &x);
      timer++;
      int index = findBook(shelf, count, x);
      if (index == -1) {
        printf("-1 ");
      } else {
        printf("%d ", shelf[index].popularity);
        shelf[index].lastAccess = timer;
      }
    }
  }
  return 0;
}
