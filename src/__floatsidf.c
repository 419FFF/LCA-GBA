#include "common.h"

typedef struct
{
  int cls;
  unsigned int sign;
  int normal_exp;
  union { unsigned long long ll; } fraction;
} fp_number_type;
extern double sub_08019690(fp_number_type *);
double __floatsidf(int arg_a)
{
  fp_number_type in;
  in.cls = 3;
  in.sign = arg_a < 0;
  if (!arg_a)
  {
    in.cls = 2;
  }
  else
  {
    in.normal_exp = 60;
    if (in.sign)
    {
      if (arg_a == (int)0x80000000)
        return -2147483648.0;
      in.fraction.ll = (-arg_a);
    }
    else
      in.fraction.ll = arg_a;
    while (in.fraction.ll < ((unsigned long long)1 << 60))
    {
      in.fraction.ll <<= 1;
      in.normal_exp--;
    }
  }
  return sub_08019690(&in);
}
