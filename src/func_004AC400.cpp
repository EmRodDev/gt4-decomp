/* compiler: ee-gcc2.96-no-strict-aliasing */

inline static float t0_to_float(void)
{
  float f;
  asm("mtc1 $8, %0" : "=f"(f) : : "$8");
  return f;
}

extern float func_004AC400(void)
{
  float new_var;
  float new_var2;
 do { asm volatile("vrnext.x $vf1, R"); asm volatile("qmfc2.ni $8, $vf1" : : : "$8"); } while (0);
  new_var2 = t0_to_float() - 1.0f;
  if (new_var)
  {
    new_var = t0_to_float() - 1.0f;
    return new_var;
  }
  else
  {
    new_var = new_var2;
    return new_var;
  }
}
