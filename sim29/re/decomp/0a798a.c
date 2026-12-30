// ccp_cal_page_magic @ 0a798a  (10 bytes)

/* Returns 32-bit signature 0x54454544 ("DEET") identifying Siemens VDO ETK/CCP calibration-RAM page
   switcher */

undefined4 ccp_cal_page_magic(void)

{
  return 0x54454544;
}


/* ---- disassembly ----
0a798a  mov r4,#0x4544
0a798e  mov r5,#0x5445
0a7992  rets
*/
