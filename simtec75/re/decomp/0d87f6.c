// lam_o2_down_plaus_cond @ 0d87f6  (52 bytes)

/* set 0xF4F6.0 (rear O2 valid) when 0xF4F8 outside cal 0x70856..0x7085A or 0xE45C>0x707AA
   (verified) */

void lam_o2_down_plaus_cond(void)

{
  if ((DAT_00f4f6 & 1) == 0) {
    if (((v_lam_o2_dn_adc < c_o2_dn_valid_v_lo) || (c_o2_dn_valid_v_hi < v_lam_o2_dn_adc)) ||
       (c_o2_dn_fc_cattemp_min < v_cat_temp_scaled)) {
      DAT_00f4f6 = DAT_00f4f6 | 1;
      return;
    }
    DAT_00f4f6 = DAT_00f4f6 & 0xfffe;
  }
  return;
}


/* ---- disassembly ----
0d87f6  mov r12,0xf4f6
0d87fa  jb r12.0x0,0x0d8828
0d87fe  mov r12,0xf4f8
0d8802  cmp r12,0x856
0d8806  jmpr cc_C,0x0d8818
0d8808  cmp r12,0x85a
0d880c  jmpr cc_UGT,0x0d8818
0d880e  mov r13,0xe45c
0d8812  cmp r13,0x7aa
0d8816  jmpr cc_ULE,0x0d8820
0d8818  LAB_0d8818: mov r12,#0x1
0d881a  or 0xf4f6,r12
0d881e  rets
0d8820  LAB_0d8820: mov r12,#0xfffe
0d8824  and 0xf4f6,r12
0d8828  LAB_0d8828: rets
*/
