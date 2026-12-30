// misf_roughroad_reset @ 0cb5d0  (66 bytes)

/* Clears 4-segment roughness history 0xD150[0..3], peak/window accumulators 0xD144..0xD14E, and
   flags 0xFD54.2..5, v_mon_flags_fd52.12..15 */

void misf_roughroad_reset(void)

{
  ushort uVar1;
  byte bVar2;
  
  DAT_00d144 = 0;
  DAT_00d146 = 0;
  bVar2 = 0;
  do {
    (&v_misf_rough_hist)[bVar2] = 0;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 4);
  DAT_00d148 = 0;
  DAT_00d14a = 0;
  DAT_00d14e = 0;
  DAT_00d14c = 0;
  uVar1 = v_misf_flags_a;
  v_misf_flags_a = uVar1 & 0xffef;
  uVar1 = v_misf_flags_a;
  v_misf_flags_a = uVar1 & 0xfff7;
  uVar1 = v_misf_flags_a;
  v_misf_flags_a = uVar1 & 0xfffb;
  uVar1 = v_mon_flags_fd52;
  v_mon_flags_fd52 = uVar1 & 0xefff;
  uVar1 = v_mon_flags_fd52;
  v_mon_flags_fd52 = uVar1 & 0x7fff;
  uVar1 = v_mon_flags_fd52;
  v_mon_flags_fd52 = uVar1 & 0xbfff;
  uVar1 = v_mon_flags_fd52;
  v_mon_flags_fd52 = uVar1 & 0xdfff;
  uVar1 = v_misf_flags_a;
  v_misf_flags_a = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
0cb5d0  mov [-r0],r6
0cb5d2  mov 0xd144,0xff1c
0cb5d6  mov 0xd146,0xff1c
0cb5da  movb RL6,#0x0
0cb5dc  LAB_0cb5dc: mov r4,#0x0
0cb5de  movbz r5,RL6
0cb5e0  shl r5,#0x1
0cb5e2  mov [r5+#0xd150],r4
0cb5e6  addb RL6,#0x1
0cb5e8  movbz r4,RL6
0cb5ea  cmp r4,#0x3
0cb5ec  jmpr cc_SLE,0x0cb5dc
0cb5ee  mov 0xd148,0xff1c
0cb5f2  mov 0xd14a,0xff1c
0cb5f6  mov 0xd14e,0xff1c
0cb5fa  mov 0xd14c,0xff1c
0cb5fe  bclr 0xfd54.0x4
0cb600  bclr 0xfd54.0x3
0cb602  bclr 0xfd54.0x2
0cb604  bclr 0xfd52.0xc
0cb606  bclr 0xfd52.0xf
0cb608  bclr 0xfd52.0xe
0cb60a  bclr 0xfd52.0xd
0cb60c  bclr 0xfd54.0x5
0cb60e  mov r6,[r0+]
0cb610  rets
*/
