// ac_press_boot_init @ 09d69a  (10 bytes)

/* Boot init (0dd90c): initializes A/C refrigerant pressure v_ac_press (0xE01B) = default cal
   0xF17C2 */

void ac_press_boot_init(void)

{
  v_ac_press = DAT_0f17c2;
  return;
}


/* ---- disassembly ----
09d69a  movb RL4,0x17c2
09d69e  movb 0xe01b,RL4
09d6a2  rets
*/
