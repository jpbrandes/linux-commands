#include <stdio.h>
#include <time.h>

void print_current_date(void) {

  time_t now = time(NULL);
  struct tm *actual_date = localtime(&now);

  if (actual_date == NULL) {
    perror("localtime");
    return;
  }

  printf("Current date: %d-%d-%02d %02d:%02d:%02d\n",
   actual_date->tm_mday, 
   actual_date->tm_mon + 1, 
   actual_date->tm_year + 1900, 
   actual_date->tm_hour, 
   actual_date->tm_min, 
   actual_date->tm_sec);
  
}

int main()
{
  
  print_current_date();

  return 0;
  
}