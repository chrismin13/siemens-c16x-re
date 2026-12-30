// lam_pi_osc_adapt_enable @ 0c3a08  (120 bytes)

/* Check steady ECT/RPM/load window (0xF1F47, 0xF1C7D..E, 0xF1B9E..F) and debounce switching-period
   adaptation enable 0xFDB6.10/.11 */

void lam_pi_osc_adapt_enable(short param_1)

{
  ushort uVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = v_lam_cl_flags;
  if ((((((uVar1 & 1) == 0) || (bVar2 = v_ect, bVar2 <= DAT_0f1f47)) ||
       (bVar2 = v_rpm_u8, bVar2 <= DAT_0f1c7e)) ||
      ((bVar2 = v_rpm_u8, DAT_0f1c7d <= bVar2 || (bVar2 = v_air_load_u8, bVar2 <= DAT_0f1b9f)))) ||
     ((bVar2 = v_air_load_u8, DAT_0f1b9e <= bVar2 ||
      (uVar1 = v_fan_evap_flags_fd28, (uVar1 & 0x8000) != 0)))) {
    *(undefined1 *)((uint3)(param_1 + 0x5aU & 0x3fff) + 0xf0000) = 0;
    uVar1 = v_lam_adapt_flags;
    v_lam_adapt_flags = uVar1 & 0xfbff;
  }
  else {
    uVar1 = param_1 + 0x5a;
    if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < DAT_0f1b21) {
      *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + '\x01';
      uVar1 = v_lam_adapt_flags;
      v_lam_adapt_flags = uVar1 & 0xfbff;
    }
    else {
      uVar1 = v_lam_adapt_flags;
      v_lam_adapt_flags = uVar1 | 0x400;
      uVar1 = v_lam_adapt_flags;
      if (((uVar1 & 0x800) == 0) && (DAT_0f2280 != '\0')) {
        v_lam_osc_trim_lean = 0;
        v_lam_osc_trim_rich = 0;
      }
    }
  }
  uVar3 = v_lam_adapt_flags;
  uVar1 = v_lam_adapt_flags;
  uVar4 = v_lam_adapt_flags;
  v_lam_adapt_flags = uVar4 & 0xf7ff | ((uVar1 & 0x400) >> 10) << 0xb;
  return;
}


/* ---- disassembly ----
0c3a08  jnb 0xfdae.0x0,0x0c3a72
0c3a0c  movb RL4,0xe30e
0c3a10  cmpb RL4,0x1f47
0c3a14  jmpr cc_ULE,0x0c3a72
0c3a16  movb RL5,0x1c7e
0c3a1a  cmpb RL5,0xe2c0
0c3a1e  jmpr cc_NC,0x0c3a72
0c3a20  movb RL3,0xe2c0
0c3a24  cmpb RL3,0x1c7d
0c3a28  jmpr cc_NC,0x0c3a72
0c3a2a  movb RL2,0x1b9f
0c3a2e  cmpb RL2,0xe254
0c3a32  jmpr cc_NC,0x0c3a72
0c3a34  movb RL1,0xe254
0c3a38  cmpb RL1,0x1b9e
0c3a3c  jmpr cc_NC,0x0c3a72
0c3a3e  jb 0xfd28.0xf,0x0c3a72
0c3a42  mov r13,r12
0c3a44  add r13,#0x5a
0c3a48  movb RL4,[r13]
0c3a4a  cmpb RL4,0x1b21
0c3a4e  jmpr cc_NC,0x0c3a5a
0c3a50  movb RL4,[r13]
0c3a52  addb RL4,#0x1
0c3a54  movb [r13],RL4
0c3a56  bclr 0xfdb6.0xa
0c3a58  jmpr cc_UC,0x0c3a7a
0c3a5a  LAB_0c3a5a: bset 0xfdb6.0xa
0c3a5c  jb 0xfdb6.0xb,0x0c3a7a
0c3a60  movb RL4,0x2280
0c3a64  cmpb RL4,#0x0
0c3a66  jmpr cc_EQ,0x0c3a7a
0c3a68  mov 0xc32a,0xff1c
0c3a6c  mov 0xc32c,0xff1c
0c3a70  jmpr cc_UC,0x0c3a7a
0c3a72  LAB_0c3a72: movb RL4,#0x0
0c3a74  movb [r12+#0x5a],RL4
0c3a78  bclr 0xfdb6.0xa
0c3a7a  LAB_0c3a7a: bmov 0xfdb6.0xb,0xfdb6.0xa
0c3a7e  rets
*/
