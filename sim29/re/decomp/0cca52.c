// sys_wdm_qa_tq_cmp @ 0cca52  (94 bytes)

/* Level-3 WDM Q/A self-test torque compare (copy of mon_tq_cmp_check 096366): compares
   sat(0xE29C-0xE485) vs DO-NOT-EDIT map 0x935D8 and scalars 0xF174A/0xF17A0 -> 0xFDBA.14 (S75
   0c7858) */

void sys_wdm_qa_tq_cmp(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  byte bVar4;
  byte bVar5;
  
  uVar3 = v_wdm_qa_flags_a;
  if ((uVar3 & 1) != 0) {
    uVar1 = v_wdm_qa_tq_act;
    uVar2 = v_wdm_qa_perm_tq._1_1_;
    bVar4 = lib_sub_sat_u8(uVar1,uVar2);
    DAT_00e2a2 = bVar4;
    uVar1 = DAT_00e290;
    uVar2 = v_wdm_qa_perm_tq._1_1_;
    bVar5 = lib_map2d_u8_x8y8(0x75d8,uVar1,uVar2);
    DAT_00e2a3 = bVar5;
    if (bVar5 < bVar4) {
      sys_wdm_qa_cnt_inc(0xe295,0,c_wdm_qa_tq_step,c_wdm_qa_tq_lim);
      uVar3 = PSW;
      if ((uVar3 & 0x40) != 0) {
        uVar3 = v_wdm_qa_flags_b;
        v_wdm_qa_flags_b = uVar3 | 0x4000;
      }
    }
    else {
      sys_wdm_qa_cnt_dec(0xe295,0);
    }
  }
  return;
}


/* ---- disassembly ----
0cca52  mov [-r0],r7
0cca54  mov [-r0],r6
0cca56  jnb 0xfdb8.0x0,0x0ccaaa
0cca5a  movbz r12,0xe29c
0cca5e  movbz r13,0xe485
0cca62  calls 0x099064
0cca66  movb RL7,RL4
0cca68  movb 0xe2a2,RL4
0cca6c  mov r12,#0x75d8
0cca70  movbz r13,0xe290
0cca74  movbz r14,0xe485
0cca78  calls 0x0978a6
0cca7c  movb RL6,RL4
0cca7e  movb 0xe2a3,RL4
0cca82  cmpb RL7,RL6
0cca84  jmpr cc_ULE,0x0ccaa0
0cca86  mov r12,#0xe295
0cca8a  mov r13,#0x0
0cca8c  movbz r14,0x174a
0cca90  movbz r15,0x17a0
0cca94  calls 0x0cc5d8
0cca98  jnb 0xff10.0x6,0x0ccaaa
0cca9c  bset 0xfdba.0xe
0cca9e  jmpr cc_UC,0x0ccaaa
0ccaa0  LAB_0ccaa0: mov r12,#0xe295
0ccaa4  mov r13,#0x0
0ccaa6  calls 0x0cc5fe
0ccaaa  LAB_0ccaaa: mov r6,[r0+]
0ccaac  mov r7,[r0+]
0ccaae  rets
*/
