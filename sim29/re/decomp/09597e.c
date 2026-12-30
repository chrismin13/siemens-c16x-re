// mon_limp_rpm_check @ 09597e  (110 bytes)

/* slot 2 (40 ms, flow 0xE3C6): if 0xFD58.14 (limp req) & mon rpm 0xE2CE > 0xF3F3F (84=2688 rpm) &
   (0xF54A & 0xF)!=0 (any inj active), debounced 0xF3F10/0xF3F1F (1/12) -> 0xFD5C.3 -> heavy
   reaction (S75 0a5460) */

void mon_limp_rpm_check(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  
  cVar2 = v_mon_flow_slot2;
  v_mon_flow_slot2 = cVar2 + '\x05';
  uVar3 = v_mon_cpl_bits_a;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | (uVar3 >> 0xf ^ 1) << 6;
  uVar3 = PSW;
  if ((uVar3 & 1) != 0) {
    uVar3 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar3 | 0x80;
    uVar3 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar3 & 0xbfff;
  }
  uVar3 = v_mon_enable_flags;
  if ((((uVar3 & 0x4000) == 0) || (bVar1 = v_mon_rpm, bVar1 <= c_mon_limp_rpm_cap)) ||
     ((DAT_00f54a & 0xf) == 0)) {
    mon_cnt_dec(0xe2cc,0xe2cd);
  }
  else {
    mon_cnt_inc(0xe2cc,0xe2cd,c_mon_limp_rpm_step,c_mon_limp_rpm_lim);
    uVar3 = PSW;
    if ((uVar3 & 0x40) != 0) {
      uVar3 = v_mon_flags_fd5c;
      v_mon_flags_fd5c = uVar3 | 8;
      uVar3 = v_mon_cpl_bits_a;
      v_mon_cpl_bits_a = uVar3 & 0x7fff;
      uVar3 = v_mon_flags_fd5c;
      if ((uVar3 & 8) == 0) {
        uVar3 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar3 | 0x80;
        uVar3 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar3 & 0xbfff;
      }
    }
  }
  cVar2 = v_mon_flow_slot2;
  v_mon_flow_slot2 = cVar2 << 1;
  return;
}


/* ---- disassembly ----
09597e  movb RL4,#0x5
095980  addb 0xe3c6,RL4
095984  bmovn 0xff10.0x6,0xfdee.0xf
095988  bcmp 0xfd5c.0x3,0xff10.0x6
09598c  jnb 0xff10.0x0,0x095994
095990  bset 0xfd9a.0x7
095992  bclr 0xfdf0.0xe
095994  LAB_095994: jnb 0xfd58.0xe,0x0959d4
095998  movb RL4,0xe2ce
09599c  cmpb RL4,0x3f3f
0959a0  jmpr cc_ULE,0x0959d4
0959a2  movb RL4,0xf54a
0959a6  andb RL4,#0xf
0959aa  cmpb RL4,#0x0
0959ac  jmpr cc_EQ,0x0959d4
0959ae  mov r12,#0xe2cc
0959b2  mov r13,#0xe2cd
0959b6  movbz r14,0x3f10
0959ba  movbz r15,0x3f1f
0959be  calls 0x094002
0959c2  jnb 0xff10.0x6,0x0959e0
0959c6  bset 0xfd5c.0x3
0959c8  bclr 0xfdee.0xf
0959ca  jb 0xfd5c.0x3,0x0959e0
0959ce  bset 0xfd9a.0x7
0959d0  bclr 0xfdf0.0xe
0959d2  jmpr cc_UC,0x0959e0
0959d4  LAB_0959d4: mov r12,#0xe2cc
0959d8  mov r13,#0xe2cd
0959dc  calls 0x094046
0959e0  LAB_0959e0: movbz r4,0xe3c6
0959e4  shl r4,#0x1
0959e6  movb 0xe3c6,RL4
0959ea  rets
*/
