// io_cc10_capture_init @ 095be0  (20 bytes)

/* Sets up the fault line of the throttle motor bridge: P2.10 is an input, CC10 captures its falling
   edge (CC10IC = 0x4F). The interrupt 09fff0 takes P3.1 low (bridge off) if it was high and sets
   FD92.0; 0c7b78 then reports fault 0x40 symptom 4 (P2118, throttle motor bridge) */

void io_cc10_capture_init(void)

{
  DP2 = DP2 & 0xfbff;
  __atomic(1);
  CCM2 = CCM2 & 0xf0ff | 0x200;
  __atomic(1);
  CC10IC = CC10IC & 0xffb0 | 0xff;
  return;
}


/* ---- disassembly ----
095be0  extr #0x1
095be2  bclr 0xffc2.0xa
095be4  bclr 0xffc2.0xa
095be6  atomic #0x1
095be8  bfldh 0xff56,#0xf,#0x2
095bec  atomic #0x1
095bee  bfldl 0xff8c,#0x4f,#0xff
095bf2  rets
*/
