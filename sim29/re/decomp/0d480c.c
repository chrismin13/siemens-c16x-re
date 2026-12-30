// fuel_cyl_trim_100ms @ 0d480c  (396 bytes)

/* 100 ms (0d3c8a) per-cylinder fuel trim multiplier calc: applies diag/cal trim (0xF1FF4..0xF1FFC)
   and L2 reaction trims 0xCAE2..0xCAE8 (when v_mon_reaction_flags.4) -> 0xF8E0..0xF8E6 */

void fuel_cyl_trim_100ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  byte bVar4;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x100) == 0) {
    uVar1 = v_thr_misf_flags;
    if ((uVar1 & 2) == 0) {
      uVar1 = DAT_00ca92;
      if ((uVar1 & 0x80) == 0) {
        uVar1 = DAT_00fd76;
        DAT_00fd76 = uVar1 & 0xbfff;
        DAT_00d2c6 = 0xfff;
      }
      else {
        uVar1 = DAT_00fd76;
        DAT_00fd76 = uVar1 | 0x4000;
        uVar1 = DAT_00cac6;
        DAT_00d2c6 = uVar1 >> 3;
      }
    }
    else {
      uVar1 = DAT_00fd76;
      DAT_00fd76 = uVar1 | 0x4000;
      bVar4 = v_fuel_vid_run_fac;
      DAT_00d2c6 = (ushort)bVar4 << 6;
    }
  }
  else {
    uVar1 = DAT_00fd76;
    DAT_00fd76 = uVar1 & 0xbfff;
    DAT_00d2c6 = 0xfff;
  }
  uVar1 = DAT_00fd76;
  if ((uVar1 & 0x4000) == 0) {
    bVar4 = 0;
    do {
      (&DAT_00d2be)[bVar4] = DAT_0f1ff4;
      bVar4 = bVar4 + 1;
    } while (bVar4 < 4);
  }
  else {
    uVar3 = DAT_00fd76;
    if (((byte)((ushort)uVar3 >> 8) & 0x40) == 0x40) {
      bVar4 = 0;
      do {
        uVar3 = DAT_00d2c6;
        (&DAT_00d2be)[bVar4] = uVar3;
        bVar4 = bVar4 + 1;
      } while (bVar4 < 4);
    }
    else {
      bVar4 = 0;
      do {
        (&DAT_00d2be)[bVar4] = DAT_0f1ff4;
        bVar4 = bVar4 + 1;
      } while (bVar4 < 4);
    }
  }
  uVar1 = v_mon_reaction_flags;
  if ((uVar1 & 0x10) == 0) {
    uVar3 = DAT_00d2be;
    uVar3 = lib_mul_u16_shrn_sat(uVar3,DAT_0f1ff6,0xc);
    DAT_00f8e0 = uVar3;
    uVar3 = DAT_00d2c0;
    uVar3 = lib_mul_u16_shrn_sat(uVar3,DAT_0f1ff8,0xc);
    DAT_00f8e2 = uVar3;
    uVar3 = DAT_00d2c2;
    uVar3 = lib_mul_u16_shrn_sat(uVar3,DAT_0f1ffa,0xc);
    DAT_00f8e4 = uVar3;
    uVar3 = DAT_00d2c4;
    uVar3 = lib_mul_u16_shrn_sat(uVar3,DAT_0f1ffc,0xc);
    DAT_00f8e6 = uVar3;
  }
  else {
    uVar2 = DAT_00d2be;
    uVar3 = DAT_00cae2;
    uVar3 = lib_mul_u16_shrn_sat(uVar2,uVar3,0xc);
    uVar3 = lib_mul_u16_shrn_sat(uVar3,DAT_0f1ff6,0xc);
    DAT_00f8e0 = uVar3;
    uVar2 = DAT_00d2c0;
    uVar3 = DAT_00cae4;
    uVar3 = lib_mul_u16_shrn_sat(uVar2,uVar3,0xc);
    uVar3 = lib_mul_u16_shrn_sat(uVar3,DAT_0f1ff8,0xc);
    DAT_00f8e2 = uVar3;
    uVar2 = DAT_00d2c2;
    uVar3 = DAT_00cae6;
    uVar3 = lib_mul_u16_shrn_sat(uVar2,uVar3,0xc);
    uVar3 = lib_mul_u16_shrn_sat(uVar3,DAT_0f1ffa,0xc);
    DAT_00f8e4 = uVar3;
    uVar2 = DAT_00d2c4;
    uVar3 = DAT_00cae8;
    uVar3 = lib_mul_u16_shrn_sat(uVar2,uVar3,0xc);
    uVar3 = lib_mul_u16_shrn_sat(uVar3,DAT_0f1ffc,0xc);
    DAT_00f8e6 = uVar3;
  }
  return;
}


/* ---- disassembly ----
0d480c  mov [-r0],r9
0d480e  mov [-r0],r8
0d4810  mov [-r0],r6
0d4812  jnb 0xfd30.0x8,0x0d4822
0d4816  bclr 0xfd76.0xe
0d4818  mov r4,#0xfff
0d481c  mov 0xd2c6,r4
0d4820  jmpr cc_UC,0x0d4854
0d4822  LAB_0d4822: jnb 0xfd0e.0x1,0x0d4834
0d4826  bset 0xfd76.0xe
0d4828  movbz r4,0xe002
0d482c  shl r4,#0x6
0d482e  mov 0xd2c6,r4
0d4832  jmpr cc_UC,0x0d4854
0d4834  LAB_0d4834: mov r4,0xca92
0d4838  jnb r4.0x7,0x0d484a
0d483c  bset 0xfd76.0xe
0d483e  mov r5,0xcac6
0d4842  shr r5,#0x3
0d4844  mov 0xd2c6,r5
0d4848  jmpr cc_UC,0x0d4854
0d484a  LAB_0d484a: bclr 0xfd76.0xe
0d484c  mov r4,#0xfff
0d4850  mov 0xd2c6,r4
0d4854  LAB_0d4854: jb 0xfd76.0xe,0x0d486e
0d4858  movb RL6,#0x0
0d485a  LAB_0d485a: mov r4,0x1ff4
0d485e  movbz r5,RL6
0d4860  shl r5,#0x1
0d4862  mov [r5+#0xd2be],r4
0d4866  addb RL6,#0x1
0d4868  cmpb RL6,#0x4
0d486a  jmpr cc_C,0x0d485a
0d486c  jmpr cc_UC,0x0d48a2
0d486e  LAB_0d486e: movb RL4,#0x0
0d4870  bmov r4.0x0,0xfd76.0xe
0d4874  cmpb RL4,#0x1
0d4876  jmpr cc_NE,0x0d488e
0d4878  movb RL6,#0x0
0d487a  LAB_0d487a: mov r4,0xd2c6
0d487e  movbz r5,RL6
0d4880  shl r5,#0x1
0d4882  mov [r5+#0xd2be],r4
0d4886  addb RL6,#0x1
0d4888  cmpb RL6,#0x4
0d488a  jmpr cc_C,0x0d487a
0d488c  jmpr cc_UC,0x0d48a2
0d488e  LAB_0d488e: movb RL6,#0x0
0d4890  LAB_0d4890: mov r4,0x1ff4
0d4894  movbz r5,RL6
0d4896  shl r5,#0x1
0d4898  mov [r5+#0xd2be],r4
0d489c  addb RL6,#0x1
0d489e  cmpb RL6,#0x4
0d48a0  jmpr cc_C,0x0d4890
0d48a2  LAB_0d48a2: jnb 0xfd34.0x4,0x0d4938
0d48a6  mov r12,0xd2be
0d48aa  mov r13,0xcae2
0d48ae  mov r14,#0xc
0d48b0  calls 0x098cda
0d48b4  mov r9,r4
0d48b6  mov r12,r9
0d48b8  mov r13,0x1ff6
0d48bc  mov r14,#0xc
0d48be  calls 0x098cda
0d48c2  mov r8,r4
0d48c4  mov r4,r8
0d48c6  mov 0xf8e0,r4
0d48ca  mov r12,0xd2c0
0d48ce  mov r13,0xcae4
0d48d2  mov r14,#0xc
0d48d4  calls 0x098cda
0d48d8  mov r9,r4
0d48da  mov r12,r9
0d48dc  mov r13,0x1ff8
0d48e0  mov r14,#0xc
0d48e2  calls 0x098cda
0d48e6  mov r8,r4
0d48e8  mov r4,r8
0d48ea  mov 0xf8e2,r4
0d48ee  mov r12,0xd2c2
0d48f2  mov r13,0xcae6
0d48f6  mov r14,#0xc
0d48f8  calls 0x098cda
0d48fc  mov r9,r4
0d48fe  mov r12,r9
0d4900  mov r13,0x1ffa
0d4904  mov r14,#0xc
0d4906  calls 0x098cda
0d490a  mov r8,r4
0d490c  mov r4,r8
0d490e  mov 0xf8e4,r4
0d4912  mov r12,0xd2c4
0d4916  mov r13,0xcae8
0d491a  mov r14,#0xc
0d491c  calls 0x098cda
0d4920  mov r9,r4
0d4922  mov r12,r9
0d4924  mov r13,0x1ffc
0d4928  mov r14,#0xc
0d492a  calls 0x098cda
0d492e  mov r8,r4
0d4930  mov r4,r8
0d4932  mov 0xf8e6,r4
0d4936  jmpr cc_UC,0x0d4990
0d4938  LAB_0d4938: mov r12,0xd2be
0d493c  mov r13,0x1ff6
0d4940  mov r14,#0xc
0d4942  calls 0x098cda
0d4946  mov r8,r4
0d4948  mov r4,r8
0d494a  mov 0xf8e0,r4
0d494e  mov r12,0xd2c0
0d4952  mov r13,0x1ff8
0d4956  mov r14,#0xc
0d4958  calls 0x098cda
0d495c  mov r8,r4
0d495e  mov r4,r8
0d4960  mov 0xf8e2,r4
0d4964  mov r12,0xd2c2
0d4968  mov r13,0x1ffa
0d496c  mov r14,#0xc
0d496e  calls 0x098cda
0d4972  mov r8,r4
0d4974  mov r4,r8
0d4976  mov 0xf8e4,r4
0d497a  mov r12,0xd2c4
0d497e  mov r13,0x1ffc
0d4982  mov r14,#0xc
0d4984  calls 0x098cda
0d4988  mov r8,r4
0d498a  mov r4,r8
0d498c  mov 0xf8e6,r4
0d4990  LAB_0d4990: mov r6,[r0+]
0d4992  mov r8,[r0+]
0d4994  mov r9,[r0+]
0d4996  rets
*/
