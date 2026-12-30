// sens_app2_range_diag @ 0d0bf4  (230 bytes)

/* Called by 0d04d4: checks APP2 ADC 0xC94C outside [0xF210A=34, 0xF2108=951] or ADC fault 0xC946.1
   -> DTC 0x2B via 0ae28c */

void sens_app2_range_diag(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = v_can_rx_flags_a;
  if (((uVar1 & 4) == 0) || (uVar1 = v_mon_ped_flags, (uVar1 & 0x400) != 0)) {
    uVar3 = 0;
    uVar1 = v_pedal_flags_b;
    v_pedal_flags_b = uVar1 & 0xdfff;
  }
  else {
    uVar1 = v_pedal_flags_b;
    v_pedal_flags_b = uVar1 | 0x2000;
    uVar3 = 0x10;
    uVar1 = v_can_rx_flags_a;
    if ((uVar1 & 2) == 0) {
      uVar1 = DAT_00c94c;
      if (uVar1 < c_app2_adc_lo_flt) {
        uVar3 = 0x12;
      }
      else {
        uVar1 = DAT_00c94c;
        if (c_app2_adc_hi_flt < uVar1) {
          uVar3 = 0x14;
        }
        else {
          uVar1 = v_pedal_flags_b;
          v_pedal_flags_b = uVar1 & 0xdfff;
        }
      }
    }
    else {
      uVar3 = 0x11;
    }
  }
  *(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) & 0xffef | (uVar3 >> 4) << 4;
  if ((uVar3 >> 4 != 0) &&
     (((*(ushort *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) & 0x200) == 0 || ((uVar3 & 0xf) != 0))))
  {
    obd_fault_report_deb(0x2b,uVar3,DAT_0f1739,DAT_0f178f,1);
    uVar2 = PSW;
  }
  uVar2 = PSW;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = v_pedal_flags_a;
  uVar3 = PSW;
  uVar1 = v_pedal_flags_a;
  v_pedal_flags_a = uVar1 & 0xefff | ((uVar3 & 0x40) >> 6) << 0xc;
  uVar2 = PSW;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = v_pedal_flags_b;
  uVar3 = PSW;
  uVar1 = v_pedal_flags_b;
  v_pedal_flags_b = uVar1 & 0xfffb | ((uVar3 & 0x40) >> 6) << 2;
  DAT_00e2db = (byte)*(undefined2 *)((uint3)(DAT_0924ca & 0x3fff) + 0xf0000) & 0xf;
  uVar1 = v_pedal_flags_a;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = v_pedal_flags_b;
    v_pedal_flags_b = uVar1 & 0xdfff;
  }
  return;
}


/* ---- disassembly ----
0d0bf4  mov [-r0],r9
0d0bf6  mov r4,0xc946
0d0bfa  jnb r4.0x2,0x0d0c3a
0d0bfe  jb 0xfd64.0xa,0x0d0c3a
0d0c02  bset 0xfd62.0xd
0d0c04  mov r9,#0x10
0d0c08  mov r5,0xc946
0d0c0c  jnb r5.0x1,0x0d0c16
0d0c10  mov r9,#0x11
0d0c14  jmpr cc_UC,0x0d0c3e
0d0c16  LAB_0d0c16: mov r4,0xc94c
0d0c1a  cmp r4,0x210a
0d0c1e  jmpr cc_NC,0x0d0c26
0d0c20  mov r9,#0x12
0d0c24  jmpr cc_UC,0x0d0c3e
0d0c26  LAB_0d0c26: mov r4,0xc94c
0d0c2a  cmp r4,0x2108
0d0c2e  jmpr cc_ULE,0x0d0c36
0d0c30  mov r9,#0x14
0d0c34  jmpr cc_UC,0x0d0c3e
0d0c36  LAB_0d0c36: bclr 0xfd62.0xd
0d0c38  jmpr cc_UC,0x0d0c3e
0d0c3a  LAB_0d0c3a: mov r9,#0x0
0d0c3c  bclr 0xfd62.0xd
0d0c3e  LAB_0d0c3e: mov r4,#0x10
0d0c42  and r4,r9
0d0c44  shr r4,#0x4
0d0c46  mov r5,0x64ca
0d0c4a  and r4,#0x1
0d0c4c  shl r4,#0x4
0d0c4e  mov r2,[r5]
0d0c50  and r2,#0xffef
0d0c54  or r2,r4
0d0c56  shr r4,#0x4
0d0c58  mov [r5],r2
0d0c5a  cmp r4,#0x0
0d0c5c  jmpr cc_EQ,0x0d0c9c
0d0c5e  jmpr cc_UC,0x0d0c60
0d0c60  LAB_0d0c60: mov r4,0x64ca
0d0c64  mov r5,[r4]
0d0c66  jnb r5.0x9,0x0d0c7a
0d0c6a  jmpr cc_UC,0x0d0c6c
0d0c6c  LAB_0d0c6c: mov r4,#0xf
0d0c6e  and r4,r9
0d0c70  cmp r4,#0x0
0d0c72  jmpr cc_NE,0x0d0c7a
0d0c74  jmpr cc_UC,0x0d0c76
0d0c76  LAB_0d0c76: movb RL4,#0x0
0d0c78  jmpr cc_UC,0x0d0c98
0d0c7a  LAB_0d0c7a: mov r4,#0x1
0d0c7c  mov [-r0],r4
0d0c7e  mov r12,#0x2b
0d0c82  mov r13,r9
0d0c84  movbz r14,0x1739
0d0c88  movbz r15,0x178f
0d0c8c  calls 0x0ae28c
0d0c90  add r0,#0x2
0d0c92  movb RL4,#0x0
0d0c94  bmov r4.0x0,0xff10.0x6
0d0c98  LAB_0d0c98: movbs r4,RL4
0d0c9a  jmpr cc_UC,0x0d0ca8
0d0c9c  LAB_0d0c9c: mov r4,0x64ca
0d0ca0  mov r5,[r4]
0d0ca2  shr r5,#0x8
0d0ca4  and r5,#0x1
0d0ca6  mov r4,r5
0d0ca8  LAB_0d0ca8: cmp r4,#0x0
0d0caa  bmovn 0xff10.0x6,0xff10.0x3
0d0cae  bmov 0xfd60.0xc,0xff10.0x6
0d0cb2  mov r4,0x64ca
0d0cb6  mov r5,[r4]
0d0cb8  shr r5,#0x4
0d0cba  and r5,#0x1
0d0cbc  cmp r5,#0x0
0d0cbe  bmovn 0xff10.0x6,0xff10.0x3
0d0cc2  bmov 0xfd62.0x2,0xff10.0x6
0d0cc6  mov r5,[r4]
0d0cc8  and r5,#0xf
0d0ccc  movb 0xe2db,RL5
0d0cd0  jnb 0xfd60.0xc,0x0d0cd6
0d0cd4  bclr 0xfd62.0xd
0d0cd6  LAB_0d0cd6: mov r9,[r0+]
0d0cd8  ret
*/
