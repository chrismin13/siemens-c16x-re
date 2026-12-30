// knk_trap64_sync @ 0ef84e  (86 bytes)

/* vec 0x64 TRAP 0x64 (bank 0xFC5C): re-syncs knock window base tooth (0xF42A=9/45) & cyl idx
   (0xF429=3/1) from crank phase 0xFDD4.14 */

void knk_trap64_sync(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = CC0IC;
  CC0IC = uVar1 & 0xffbf;
  uVar1 = P2;
  P2 = uVar1 & 0xfffe;
  uVar1 = CCM0;
  CCM0 = uVar1 | 7;
  uVar1 = v_crk_sync_flags;
  if ((uVar1 & 0x4000) == 0) {
    v_knk_base_tooth = '\t';
  }
  else {
    v_knk_base_tooth = '-';
  }
  uVar1 = v_crk_sync_flags;
  if ((uVar1 & 0x4000) == 0) {
    v_knk_cyl_idx = 3;
  }
  else {
    v_knk_cyl_idx = 1;
  }
  uVar1 = v_knk_win_start;
  uVar2 = v_knk_win_end;
  CC0 = (ushort)(byte)(((char)(uVar1 >> 4) + v_knk_base_tooth) - 1);
  uVar1 = CCM0;
  CCM0 = uVar1 & 0xfff9 | 0xf;
  uVar1 = CC0IC;
  CC0IC = uVar1 & 0xff7f;
  uVar1 = CC0IC;
  CC0IC = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0ef84e  scxt 0xfe10,#0xfc5c
0ef852  bclr 0xff78.0x6
0ef854  bclr 0xffc0.0x0
0ef856  bfldl 0xff52,#0x0,#0x7
0ef85a  jb 0xfdd4.0xe,0x0ef866
0ef85e  movb RL0,#0x9
0ef860  movb 0xf42a,RL0
0ef864  jmpr cc_UC,0x0ef86e
0ef866  LAB_0ef866: movb RL0,#0x2d
0ef86a  movb 0xf42a,RL0
0ef86e  LAB_0ef86e: jb 0xfdd4.0xe,0x0ef87a
0ef872  movb RL0,#0x3
0ef874  movb 0xf429,RL0
0ef878  jmpr cc_UC,0x0ef880
0ef87a  LAB_0ef87a: movb RL0,#0x1
0ef87c  movb 0xf429,RL0
0ef880  LAB_0ef880: mov r2,0xf786
0ef884  mov r3,0xf788
0ef888  mov r0,r2
0ef88a  shr r0,#0x4
0ef88c  movb RH0,0xf42a
0ef890  addb RL0,RH0
0ef892  subb RL0,#0x1
0ef894  movbz 0xfe80,RL0
0ef898  bfldl 0xff52,#0x6,#0xf
0ef89c  bclr 0xff78.0x7
0ef89e  bset 0xff78.0x6
0ef8a0  pop 0xfe10
0ef8a2  reti
*/
