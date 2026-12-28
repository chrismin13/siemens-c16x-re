// air_pulsation_detect @ 0c47fa  (178 bytes)

/* intake pulsation flag FD54.3 from MAF ripple D6D4. Threshold curve 71CA0 is flat 65535 in
   SA58300A, so the flag can never set (and the MAF is not fitted) */

void air_pulsation_detect(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  if (((c_air_puls_max_rpm32 <= v_rpm32) ||
      (bVar1 = lib_step1d_u8_x8(0x9dec,v_rpm32), v_thr_angle_b <= bVar1)) ||
     ((v_air_flags & 0x10) != 0)) {
    v_air_puls_cnt = 0;
    v_air_flags = v_air_flags & 0xfff7;
    return;
  }
  lib_axis_set_a_u8(0xadf,0x1c,v_rpm32);
  if ((v_air_flags & 8) == 0) {
    uVar3 = lib_abs_s16_rt(v_air_charge_grad);
    if ((uVar3 < c_air_puls_max_dload) &&
       (uVar3 = lib_split1d_u16((short)&m_air_pulsation_thr,0x1c), uVar3 < v_air_maf_puls)) {
      bVar1 = lib_step1d_u8_x8(0x9df4,v_rpm32);
      if (v_air_puls_cnt < bVar1) {
LAB_0c4896:
        v_air_puls_cnt = v_air_puls_cnt + 1;
        return;
      }
      v_air_flags = v_air_flags | 8;
    }
  }
  else {
    uVar2 = lib_split1d_u16((short)&m_air_pulsation_thr,0x1c);
    uVar3 = lib_sub_sat_u16(uVar2,c_air_puls_hyst);
    if (v_air_maf_puls < uVar3) {
      bVar1 = lib_step1d_u8_x8(0x9df4,v_rpm32);
      if (v_air_puls_cnt < bVar1) goto LAB_0c4896;
      v_air_flags = v_air_flags & 0xfff7;
    }
  }
  v_air_puls_cnt = 0;
  return;
}


/* ---- disassembly ----
0c47fa  movb RL1,0xcada
0c47fe  cmpb RL1,0x27b
0c4802  jmpa cc_NC,0x0c48a4
0c4806  mov r12,#0x9dec
0c480a  movbz r13,RL1
0c480c  calls 0x0a3fdc
0c4810  cmpb RL4,0xc1f6
0c4814  jmpa cc_NC,0x0c48a4
0c4818  jb 0xfd54.0x4,0x0c48a4
0c481c  mov r12,#0xadf
0c4820  mov r13,#0x1c
0c4824  movbz r14,0xcada
0c4828  calls 0x0a3002
0c482c  jnb 0xfd54.0x3,0x0c4860
0c4830  mov r12,#0x1ca0
0c4834  mov r13,#0x1c
0c4838  calls 0x0a31a0
0c483c  mov r12,r4
0c483e  mov r13,0x642
0c4842  calls 0x0a4eb2
0c4846  cmp r4,0xd6d4
0c484a  jmpr cc_ULE,0x0c489e
0c484c  mov r12,#0x9df4
0c4850  movbz r13,0xcada
0c4854  calls 0x0a3fdc
0c4858  cmpb RL4,0xca80
0c485c  jmpr cc_UGT,0x0c4896
0c485e  jmpr cc_UC,0x0c489c
0c4860  LAB_0c4860: mov r12,0xd6e2
0c4864  calls 0x0dfe46
0c4868  cmp r4,0x604
0c486c  jmpr cc_NC,0x0c489e
0c486e  mov r12,#0x1ca0
0c4872  mov r13,#0x1c
0c4876  calls 0x0a31a0
0c487a  cmp r4,0xd6d4
0c487e  jmpr cc_NC,0x0c489e
0c4880  mov r12,#0x9df4
0c4884  movbz r13,0xcada
0c4888  calls 0x0a3fdc
0c488c  cmpb RL4,0xca80
0c4890  jmpr cc_UGT,0x0c4896
0c4892  bset 0xfd54.0x3
0c4894  jmpr cc_UC,0x0c489e
0c4896  LAB_0c4896: subb 0xca80,0xff1e
0c489a  rets
0c489c  LAB_0c489c: bclr 0xfd54.0x3
0c489e  LAB_0c489e: movb 0xca80,0xff1c
0c48a2  rets
0c48a4  LAB_0c48a4: movb 0xca80,0xff1c
0c48a8  bclr 0xfd54.0x3
0c48aa  rets
*/
