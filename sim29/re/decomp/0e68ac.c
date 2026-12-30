// knk_window_hw_stop @ 0e68ac  (10 bytes)

/* Stop knock window HW: clears CC0IC.IE, CCM0[3:0]=0, drives P2.0 low */

void knk_window_hw_stop(void)

{
  ushort uVar1;
  
  uVar1 = CC0IC;
  CC0IC = uVar1 & 0xffbf;
  uVar1 = CCM0;
  CCM0 = uVar1 | 0xf;
  uVar1 = P2;
  P2 = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
0e68ac  bclr 0xff78.0x6
0e68ae  bfldl 0xff52,#0x0,#0xf
0e68b2  bclr 0xffc0.0x0
0e68b4  rets
*/
