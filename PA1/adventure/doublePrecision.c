#include <stdio.h>
#include <math.h>
#include <float.h>

int main() {
  double x = DBL_EPSILON, a=0, b=0, c=0;
  printf("%.16lf\n", x);
  scanf("%lf,%lf,%lf", &a, &b, &c);
  
  printf("%.20lf\n", a*a + b*b);
  printf("%.20lf\n", c*c);
  printf("%.20lf\n", 1024 * DBL_EPSILON);
  printf("%.20lf\n", 1024 * DBL_EPSILON * (a*a + b*b + c*c));
  printf("%.20lf\n", fabs (a*a + b*b - c*c));
  printf("%.20lf\n", fabs (a*a + b*b + c*c));
  
  if (fabs (a*a + b*b - c*c) <= 1024 * DBL_EPSILON * (a*a + b*b + c*c))
    printf("Pravouhly\n");
  else
    printf("spatne\n");
  return 0;
}