#include <stdio.h>

int main() {    

const char *expr = "123+";
printf("%p\n", (void *)expr);
printf("%s\n", expr);

  
return 0;
}
