// 3894. Traffic Signal Color
#include "leetcode.h"

/*
 * you are given an integer 'timer' representing the remaining time in seconds
 * of a traffic signal. the signal follows these rules: if 'timer == 0', the
 * signal is "Green", if 'timer == 30', the signaxl is "Orange", if '30 < timer
 * <= 90', the signal is "Red". return the current state of the signal. if none
 * of the above conditions are met, return "Invalid".
 */

char *trafficSignal(int timer) {
  switch (timer) {
  case 0:
    return "Green";
  case 30:
    return "Orange";
  case 31 ... 90:
    return "Red";
  default:
    return "Invalid";
  }
}

int main() {
  char *r1 = "Red";
  char *r2 = "Invalid";
  char *ts1 = trafficSignal(60);
  char *ts2 = trafficSignal(5);
  printf("%s\n", ts1);
  assert(!strcmp(ts1, r1));
  printf("%s\n", ts2);
  assert(!strcmp(ts2, r2));
}
