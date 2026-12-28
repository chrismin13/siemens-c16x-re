// cru_load_learned @ 0b34c4  (132 bytes)

/* loads 0xC7C1 from adaptive flash +0xCC..+0xCE with 2-of-3 vote (offsets 0/+1/+2); sets
   resume/overspeed window 0xD18A = C7C1*128 or cal 0x708A2 (50 km/h) when C7C1=0; called by
   nvm_app_restore_all (0dcc36) */

void cru_load_learned(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  
  if ((v_nvm_flags & 0x10) != 0) {
    uVar3 = v_nvm_blk_base;
    uVar4 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar3 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar4 = v_nvm_slot_page >> 2;
    }
    v_cru_resume_win_nvm =
         *(byte *)((uint3)(uVar3 + 0xcc) + (uint3)(uVar4 + (0xff33 < uVar3)) * 0x10000);
    bVar1 = *(char *)((uint3)(uVar3 + 0xcd) + (uint3)(uVar4 + (0xff32 < uVar3)) * 0x10000) - 1;
    bVar2 = *(char *)((uint3)(uVar3 + 0xce) + (uint3)(uVar4 + (0xff31 < uVar3)) * 0x10000) - 2;
    if (((v_cru_resume_win_nvm == bVar1) || (v_cru_resume_win_nvm == bVar2)) ||
       (v_cru_resume_win_nvm = bVar1, bVar1 == bVar2)) goto LAB_0b352c;
  }
  v_cru_resume_win_nvm = 0;
LAB_0b352c:
  if (v_cru_resume_win_nvm == 0) {
    v_cru_resume_window = c_cru_resume_win_def;
    return;
  }
  v_cru_resume_window = (ushort)v_cru_resume_win_nvm << 7;
  return;
}


/* ---- disassembly ----
0b34c4  jnb 0xfd84.0x4,0x0b3528
0b34c8  jnb 0xfd84.0x6,0x0b34de
0b34cc  mov r12,0xf68e
0b34d0  mov r13,0xf690
0b34d4  mov r14,r13
0b34d6  shl r14,#0xe
0b34d8  or r12,r14
0b34da  shr r13,#0x2
0b34dc  jmpr cc_UC,0x0b34e6
0b34de  LAB_0b34de: mov r12,0xe76e
0b34e2  mov r13,0xe770
0b34e6  LAB_0b34e6: mov r14,r12
0b34e8  mov r15,r13
0b34ea  add r14,#0xcc
0b34ee  addc r15,#0x0
0b34f0  exts r15, #0x1
0b34f2  movb RL1,[r14]
0b34f4  mov r14,r12
0b34f6  mov r15,r13
0b34f8  add r14,#0xcd
0b34fc  addc r15,#0x0
0b34fe  exts r15, #0x1
0b3500  movb RL2,[r14]
0b3502  subb RL2,#0x1
0b3504  add r12,#0xce
0b3508  addc r13,#0x0
0b350a  exts r13, #0x1
0b350c  movb RL3,[r12]
0b350e  subb RL3,#0x2
0b3510  cmpb RL1,RL2
0b3512  jmpr cc_EQ,0x0b3518
0b3514  cmpb RL1,RL3
0b3516  jmpr cc_NE,0x0b351e
0b3518  LAB_0b3518: movb 0xc7c1,RL1
0b351c  jmpr cc_UC,0x0b352c
0b351e  LAB_0b351e: cmpb RL2,RL3
0b3520  jmpr cc_NE,0x0b3528
0b3522  movb 0xc7c1,RL2
0b3526  jmpr cc_UC,0x0b352c
0b3528  LAB_0b3528: movb 0xc7c1,0xff1c
0b352c  LAB_0b352c: movb RL1,0xc7c1
0b3530  jmpr cc_NE,0x0b353c
0b3532  mov r12,0x8a2
0b3536  mov 0xd18a,r12
0b353a  rets
0b353c  LAB_0b353c: movbz r12,0xc7c1
0b3540  shl r12,#0x7
0b3542  mov 0xd18a,r12
0b3546  rets
*/
