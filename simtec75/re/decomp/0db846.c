// obd_fuel_level_init @ 0db846  (12 bytes)

/* Start value of the petrol level sender check (P0460): counters CC12, CC13 and flag FD82.10 = 0.
   Runs at start-up (0dcf56) and whenever fault 0x12 is cleared (pointer at 0x90F22) */

void obd_fuel_level_init(void)

{
  DAT_00cc13 = 0;
  DAT_00cc12 = 0;
  DAT_00fd82 = DAT_00fd82 & 0xfbff;
  return;
}


/* ---- disassembly ----
0db846  movb 0xcc13,0xff1c
0db84a  movb 0xcc12,0xff1c
0db84e  bclr 0xfd82.0xa
0db850  rets
*/
