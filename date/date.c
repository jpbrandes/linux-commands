#include <stdio.h>
#include <time.h>

int main()
{
  time_t time_variable = time(NULL);
  struct tm actual_date = *localtime(&time_variable);

  printf("Current date: %d-%d-%02d %02d:%02d:%02d\n", actual_date.tm_mday, actual_date.tm_mon + 1, actual_date.tm_year + 1900, actual_date.tm_hour, actual_date.tm_min, actual_date.tm_sec);

  return 0;
  
}