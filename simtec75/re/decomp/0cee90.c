// sens_iat_task @ 0cee90  (200 bytes)

/* called by sys_app_init and 0cf418 case 4 (500 ms): reads IAT ADC 0xF994 -> map 0x92162 -> 0xCB4F,
   jump filter 703ad, P0110 (fault 6), fallbacks 703ba/703bb */

void sens_iat_task(void)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  
  bVar2 = v_iat;
  uVar1 = (v_adc_iat & 0x3ff) >> 2;
  v_iat_adc8 = (undefined1)uVar1;
  v_iat_raw = lib_map1d_u8_x8(0xa162,uVar1);
  v_iat = v_iat_raw;
  if (c_iat_max < v_iat_raw) {
    obd_fault_report_deb(6,2);
  }
  else {
    if (c_iat_min <= v_iat_raw) {
      if (v_iat_raw < bVar2) {
        bVar3 = bVar2 - v_iat_raw;
      }
      else {
        bVar3 = v_iat_raw - bVar2;
      }
      if ((c_iat_jump_max < bVar3) && ((v_app_flags & 0x4000) == 0)) {
        v_app_flags = v_app_flags | 0x4000;
        v_iat = bVar2;
      }
      else {
        v_app_flags = v_app_flags & 0xbfff;
      }
      obd_fault_report_deb(6,0);
      v_flt_present_bits = v_flt_present_bits & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
      goto LAB_0cef30;
    }
    if (((c_ect_iat_thr <= v_ect) || ((v_app_flags & 0x200) == 0)) &&
       (v_iat = bVar2, v_ect < c_ect_iat_thr)) goto LAB_0cef30;
    v_iat = v_iat_raw;
    obd_fault_report_deb(6,1);
  }
  v_flt_present_bits = v_flt_present_bits & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
  v_iat = bVar2;
LAB_0cef30:
  if ((v_flt_present_bits & 0x40) != 0) {
    if (((v_flt_present_bits & 0x80) == 0) && (v_ect < c_iat_cold_ect_thr)) {
      v_iat = c_iat_def_cold;
    }
    else {
      v_iat = c_iat_def_warm;
    }
  }
  return;
}


/* ---- disassembly ----
0cee90  mov [-r0],r6
0cee92  movb RL6,0xcb4f
0cee96  mov r12,0xf994
0cee9a  and r12,#0x3ff
0cee9e  shr r12,#0x2
0ceea0  mov r1,r12
0ceea2  movb 0xcb4e,RL1
0ceea6  mov r12,#0xa162
0ceeaa  movbz r13,RL1
0ceeac  calls 0x0a349a
0ceeb0  movb 0xcb4f,RL4
0ceeb4  movb 0xcb50,RL4
0ceeb8  cmpb RL4,0x3af
0ceebc  jmpr cc_ULE,0x0ceec8
0ceebe  mov r12,#0x6
0ceec0  mov r13,#0x2
0ceec2  calls 0x0b6b68
0ceec6  jmpr cc_UC,0x0ceef2
0ceec8  LAB_0ceec8: movb RL1,0xcb4f
0ceecc  cmpb RL1,0x3b5
0ceed0  jmpr cc_NC,0x0ceefc
0ceed2  movb RL2,0xcb55
0ceed6  cmpb RL2,0x3be
0ceeda  jmpr cc_NC,0x0ceee0
0ceedc  jb 0xfdc6.0x9,0x0ceeea
0ceee0  LAB_0ceee0: movb RL1,0xcb55
0ceee4  cmpb RL1,0x3be
0ceee8  jmpr cc_C,0x0ceef6
0ceeea  LAB_0ceeea: mov r12,#0x6
0ceeec  mov r13,#0x1
0ceeee  calls 0x0b6b68
0ceef2  LAB_0ceef2: bmov 0xfd9e.0x6,0xfd9c.0x1
0ceef6  LAB_0ceef6: movb 0xcb4f,RL6
0ceefa  jmpr cc_UC,0x0cef30
0ceefc  LAB_0ceefc: cmpb RL6,0xcb4f
0cef00  jmpr cc_UGT,0x0cef0a
0cef02  movb RL1,0xcb4f
0cef06  subb RL1,RL6
0cef08  jmpr cc_UC,0x0cef10
0cef0a  LAB_0cef0a: movb RL1,RL6
0cef0c  subb RL1,0xcb4f
0cef10  LAB_0cef10: cmpb RL1,0x3ad
0cef14  jmpr cc_ULE,0x0cef22
0cef16  jb 0xfdc6.0xe,0x0cef22
0cef1a  movb 0xcb4f,RL6
0cef1e  bset 0xfdc6.0xe
0cef20  jmpr cc_UC,0x0cef24
0cef22  LAB_0cef22: bclr 0xfdc6.0xe
0cef24  LAB_0cef24: mov r12,#0x6
0cef26  mov r13,#0x0
0cef28  calls 0x0b6b68
0cef2c  bmov 0xfd9e.0x6,0xfd9c.0x1
0cef30  LAB_0cef30: jnb 0xfd9e.0x6,0x0cef54
0cef34  jb 0xfd9e.0x7,0x0cef4c
0cef38  movb RL6,0xcb55
0cef3c  cmpb RL6,0x366
0cef40  jmpr cc_NC,0x0cef4c
0cef42  movb RL1,0x3ba
0cef46  movb 0xcb4f,RL1
0cef4a  jmpr cc_UC,0x0cef54
0cef4c  LAB_0cef4c: movb RL6,0x3bb
0cef50  movb 0xcb4f,RL6
0cef54  LAB_0cef54: mov r6,[r0+]
0cef56  rets
*/
