// can_netcfg_from_flash @ 0b2598  (258 bytes)

/* decodes network config 0xD154 from NVM +0xA2/+0xA3 (>=2 bits set) into FD36.12/.14/.15 and
   FD38.0/.1/.3 */

void can_netcfg_from_flash(void)

{
  ushort uVar1;
  ushort uVar2;
  
  v_can_flags = v_can_flags & 0xefff;
  if ((v_nvm_flags & 0x10) == 0) {
    DAT_00c7ab = 0xff;
    DAT_00c7aa = 0xff;
  }
  else {
    uVar1 = v_nvm_blk_base;
    uVar2 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar1 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar2 = v_nvm_slot_page >> 2;
    }
    DAT_00c7aa = *(byte *)((uint3)(uVar1 + 0xa2) + (uint3)(uVar2 + (0xff5d < uVar1)) * 0x10000);
    DAT_00c7ab = *(byte *)((uint3)(uVar1 + 0xa3) + (uint3)(uVar2 + (0xff5c < uVar1)) * 0x10000);
  }
  v_can_netcfg = (ushort)DAT_00c7aa * 0x100 + (ushort)DAT_00c7ab;
  uVar1 = (v_can_netcfg & 0x5555) + ((v_can_netcfg & 0xaaaa) >> 1);
  uVar1 = (uVar1 & 0x3333) + ((uVar1 & 0xcccc) >> 2);
  uVar1 = (uVar1 & 0xf0f) + ((uVar1 & 0xf0f0) >> 4);
  if (((DAT_00c7aa == 0xff) && (DAT_00c7ab == 0xff)) || ((uVar1 & 0xff) + (uVar1 >> 8) < 2)) {
    v_can_netcfg = 0;
  }
  else {
    v_can_flags = v_can_flags | 0x1000;
  }
  if ((v_can_netcfg & 0x100) == 0) {
    v_can_flags = v_can_flags & 0xbfff;
  }
  else {
    v_can_flags = v_can_flags | 0x4000;
  }
  if ((v_can_netcfg & 0x200) == 0) {
    v_can_flags = v_can_flags & 0x7fff;
  }
  else {
    v_can_flags = v_can_flags | 0x8000;
  }
  if ((v_can_netcfg & 0x400) == 0) {
    v_can_rx_flags = v_can_rx_flags & 0xfffe;
  }
  else {
    v_can_rx_flags = v_can_rx_flags | 1;
  }
  if ((v_can_netcfg & 0x2000) == 0) {
    v_can_rx_flags = v_can_rx_flags & 0xfffd;
  }
  else {
    v_can_rx_flags = v_can_rx_flags | 2;
  }
  if ((v_can_netcfg & 0x1000) != 0) {
    v_can_rx_flags = v_can_rx_flags | 8;
    return;
  }
  v_can_rx_flags = v_can_rx_flags & 0xfff7;
  return;
}


/* ---- disassembly ----
0b2598  bclr 0xfd36.0xc
0b259a  jnb 0xfd84.0x4,0x0b25de
0b259e  jnb 0xfd84.0x6,0x0b25b4
0b25a2  mov r12,0xf68e
0b25a6  mov r13,0xf690
0b25aa  mov r14,r13
0b25ac  shl r14,#0xe
0b25ae  or r12,r14
0b25b0  shr r13,#0x2
0b25b2  jmpr cc_UC,0x0b25bc
0b25b4  LAB_0b25b4: mov r12,0xe76e
0b25b8  mov r13,0xe770
0b25bc  LAB_0b25bc: mov r14,r12
0b25be  mov r15,r13
0b25c0  add r14,#0xa2
0b25c4  addc r15,#0x0
0b25c6  caseD_b3: exts r15, #0x1
0b25c8  movb RL1,[r14]
0b25ca  movb 0xc7aa,RL1
0b25ce  add r12,#0xa3
0b25d2  addc r13,#0x0
0b25d4  exts r13, #0x1
0b25d6  movb RL2,[r12]
0b25d8  movb 0xc7ab,RL2
0b25dc  jmpr cc_UC,0x0b25e6
0b25de  LAB_0b25de: movb 0xc7ab,0xff1e
0b25e2  movb 0xc7aa,0xff1e
0b25e6  LAB_0b25e6: movbz r13,0xc7aa
0b25ea  shl r13,#0x8
0b25ec  movbz r14,0xc7ab
0b25f0  add r13,r14
0b25f2  mov r12,r13
0b25f4  mov r14,r12
0b25f6  and r14,#0x5555
0b25fa  and r12,#0xaaaa
0b25fe  shr r12,#0x1
0b2600  add r14,r12
0b2602  mov r12,r14
0b2604  and r14,#0x3333
0b2608  and r12,#0xcccc
0b260c  shr r12,#0x2
0b260e  add r14,r12
0b2610  mov r12,r14
0b2612  and r14,#0xf0f
0b2616  caseD_af: and r12,#0xf0f0
0b261a  shr r12,#0x4
0b261c  add r14,r12
0b261e  mov r12,r14
0b2620  and r14,#0xff
0b2624  and r12,#0xff00
0b2628  shr r12,#0x8
0b262a  add r14,r12
0b262c  mov r12,r14
0b262e  movb RL1,0xc7aa
0b2632  cmpb RL1,#0xff
0b2636  jmpr cc_NE,0x0b2642
0b2638  movb RL2,0xc7ab
0b263c  cmpb RL2,#0xff
0b2640  jmpr cc_EQ,0x0b264e
0b2642  LAB_0b2642: cmp r12,#0x2
0b2644  jmpr cc_C,0x0b264e
0b2646  bset 0xfd36.0xc
0b2648  mov 0xd154,r13
0b264c  jmpr cc_UC,0x0b2652
0b264e  LAB_0b264e: mov 0xd154,0xff1c
0b2652  LAB_0b2652: mov r12,0xd154
0b2656  jnb r12.0x8,0x0b265e
0b265a  bset 0xfd36.0xe
0b265c  jmpr cc_UC,0x0b2660
0b265e  LAB_0b265e: bclr 0xfd36.0xe
0b2660  LAB_0b2660: mov r12,0xd154
0b2664  jnb r12.0x9,0x0b266c
0b2668  bset 0xfd36.0xf
0b266a  jmpr cc_UC,0x0b266e
0b266c  LAB_0b266c: bclr 0xfd36.0xf
0b266e  LAB_0b266e: mov r12,0xd154
0b2672  jnb r12.0xa,0x0b267a
0b2676  bset 0xfd38.0x0
0b2678  jmpr cc_UC,0x0b267c
0b267a  LAB_0b267a: bclr 0xfd38.0x0
0b267c  LAB_0b267c: mov r12,0xd154
0b2680  jnb r12.0xd,0x0b2688
0b2684  bset 0xfd38.0x1
0b2686  jmpr cc_UC,0x0b268a
0b2688  LAB_0b2688: bclr 0xfd38.0x1
0b268a  LAB_0b268a: mov r12,0xd154
0b268e  jnb r12.0xc,0x0b2696
0b2692  bset 0xfd38.0x3
0b2694  rets
0b2696  LAB_0b2696: bclr 0xfd38.0x3
0b2698  rets
*/
