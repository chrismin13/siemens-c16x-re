// sens_temp_boot_init @ 0ced5a  (264 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* called by sys_app_init: initial ECT (0xF9B8 -> 0xCB55, fallback IAT / 70396) and radiator-outlet
   ECT2 (0xF9B6 -> 0xCB5C, if FD76.0) */

void sens_temp_boot_init(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  v_ect_adc = DAT_00f9b8 & 0x3ff;
  v_ect_adc_filt = v_ect_adc;
  v_ect_q2 = lib_map1d_u16_x16(0xa11a,v_ect_adc);
  v_ect_raw = (byte)(v_ect_q2 >> 2);
  v_ect = v_ect_raw;
  DAT_00cb61 = v_ect_raw;
  if ((((v_flt_present_bits & 0x80) != 0) || (c_ect_adc_max < v_ect_adc)) ||
     (v_ect_adc < c_ect_adc_min)) {
    uVar1 = (v_adc_iat & 0x3ff) >> 2;
    v_iat_adc8 = (undefined1)uVar1;
    v_iat = lib_map1d_u8_x8(0xa162,uVar1);
    if ((((v_flt_present_bits & 0x40) != 0) || (c_iat_max < v_iat)) ||
       (v_ect = v_iat, v_iat < c_iat_min)) {
      v_ect = c_ect_default_init;
    }
  }
  v_ect_q2 = (ushort)v_ect << 2;
  v_ect_rise_from_start = 0x80;
  v_ect_sub = v_ect;
  if ((DAT_00fd76 & 1) != 0) {
    v_ect2_adc = v_adc_ect2 & 0x3ff;
    v_ect2_q2 = lib_map1d_u16_x16(0xa12a);
    v_ect2 = (byte)(v_ect2_q2 >> 2);
    v_ect2_raw = v_ect2;
    DAT_00cb63 = v_ect2;
    if ((((DAT_00fdaa & 0x80) != 0) || (_c_ect2_adc_max < v_ect2_adc)) ||
       (v_ect2_adc < c_ect2_adc_min)) {
      uVar2 = lib_sub_sat_u8(v_ect,c_ect2_fallback_ofs);
      v_ect2 = lib_add_sat_u8(uVar2,0x40);
    }
    v_ect2_q2 = (ushort)v_ect2 << 2;
  }
  return;
}


/* ---- disassembly ----
0ced5a  mov [-r0],r6
0ced5c  mov r12,0xf9b8
0ced60  and r12,#0x3ff
0ced64  mov 0xe46c,r12
0ced68  mov 0xe47a,r12
0ced6c  mov r12,#0xa11a
0ced70  mov r13,0xe46c
0ced74  calls 0x0a363a
0ced78  mov 0xe46e,r4
0ced7c  shr r4,#0x2
0ced7e  movb 0xcb55,RL4
0ced82  movb 0xcb61,RL4
0ced86  movb 0xcb53,RL4
0ced8a  jb 0xfd9e.0x7,0x0ced9e
0ced8e  mov r6,0xe46c
0ced92  cmp r6,0x822
0ced96  jmpr cc_UGT,0x0ced9e
0ced98  cmp r6,0x824
0ced9c  jmpr cc_NC,0x0cedd6
0ced9e  LAB_0ced9e: mov r6,0xf994
0ceda2  and r6,#0x3ff
0ceda6  shr r6,#0x2
0ceda8  movb 0xcb4e,RL6
0cedac  mov r12,#0xa162
0cedb0  movbz r13,RL6
0cedb2  calls 0x0a349a
0cedb6  movb 0xcb4f,RL4
0cedba  jb 0xfd9e.0x6,0x0cedca
0cedbe  cmpb RL4,0x3af
0cedc2  jmpr cc_UGT,0x0cedca
0cedc4  cmpb RL4,0x3b5
0cedc8  jmpr cc_NC,0x0cedd0
0cedca  LAB_0cedca: movb RL1,0x396
0cedce  jmpr cc_UC,0x0cedda
0cedd0  LAB_0cedd0: movb RL1,0xcb4f
0cedd4  jmpr cc_UC,0x0cedda
0cedd6  LAB_0cedd6: movb RL1,0xcb55
0cedda  LAB_0cedda: movb 0xcb56,RL1
0cedde  movb RL6,0xcb56
0cede2  movb 0xcb55,RL6
0cede6  movbz r12,RL1
0cede8  shl r12,#0x2
0cedea  mov 0xe46e,r12
0cedee  movb RL2,#0x80
0cedf2  movb 0xcb58,RL2
0cedf6  jnb 0xfd76.0x0,0x0cee5e
0cedfa  mov r13,0xf9b6
0cedfe  and r13,#0x3ff
0cee02  mov 0xe47c,r13
0cee06  mov r12,#0xa12a
0cee0a  calls 0x0a363a
0cee0e  mov 0xe482,r4
0cee12  shr r4,#0x2
0cee14  movb 0xcb5c,RL4
0cee18  movb 0xcb5a,RL4
0cee1c  movb 0xcb63,RL4
0cee20  jb 0xfdaa.0x7,0x0cee34
0cee24  mov r6,0xe47c
0cee28  cmp r6,0x81e
0cee2c  jmpr cc_UGT,0x0cee34
0cee2e  cmp r6,0x820
0cee32  jmpr cc_NC,0x0cee4e
0cee34  LAB_0cee34: movbz r12,0xcb55
0cee38  movbz r13,0x357
0cee3c  calls 0x0a4e94
0cee40  movbz r12,RL4
0cee42  mov r13,#0x40
0cee46  calls 0x0a42ce
0cee4a  movb RL6,RL4
0cee4c  jmpr cc_UC,0x0cee52
0cee4e  LAB_0cee4e: movb RL6,0xcb5c
0cee52  LAB_0cee52: movb 0xcb5c,RL6
0cee56  movbz r12,RL6
0cee58  shl r12,#0x2
0cee5a  mov 0xe482,r12
0cee5e  LAB_0cee5e: mov r6,[r0+]
0cee60  rets
*/
