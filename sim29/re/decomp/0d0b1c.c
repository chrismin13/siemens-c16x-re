// sens_app1_duty_diag @ 0d0b1c  (216 bytes)

/* Called by 0d04d4: checks APP1 PWM duty 0xD206 outside [0xF1988=2619, 0xF1986=60296] -> DTC 0x2C
   via 0ae28c */

void sens_app1_duty_diag(void)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = DAT_00fd94;
  if (((uVar1 & 0x40) == 0) || (cVar2 = DAT_00e2d9, cVar2 != '\0')) {
    uVar4 = 0;
    uVar1 = v_pedal_flags_b;
    v_pedal_flags_b = uVar1 & 0xefff;
  }
  else {
    uVar1 = v_pedal_flags_b;
    v_pedal_flags_b = uVar1 | 0x1000;
    uVar4 = 0x10;
    uVar1 = v_app1_pwm_duty;
    if (uVar1 < c_app1_pwm_lo_flt) {
      uVar4 = 0x11;
    }
    else {
      uVar1 = v_app1_pwm_duty;
      if (c_app1_pwm_hi_flt < uVar1) {
        uVar4 = 0x12;
      }
      else {
        uVar1 = v_pedal_flags_b;
        v_pedal_flags_b = uVar1 & 0xefff;
      }
    }
  }
  *(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) & 0xffef | (uVar4 >> 4) << 4;
  if ((uVar4 >> 4 != 0) &&
     (((*(ushort *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) & 0x200) == 0 || ((uVar4 & 0xf) != 0))))
  {
    obd_fault_report_deb(0x2c,uVar4,DAT_0f173a,DAT_0f1790,1);
    uVar3 = PSW;
  }
  uVar3 = PSW;
  uVar1 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_pedal_flags_a;
  uVar4 = PSW;
  uVar1 = v_pedal_flags_a;
  v_pedal_flags_a = uVar1 & 0xf7ff | ((uVar4 & 0x40) >> 6) << 0xb;
  uVar3 = PSW;
  uVar1 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_pedal_flags_b;
  uVar4 = PSW;
  uVar1 = v_pedal_flags_b;
  v_pedal_flags_b = uVar1 & 0xfffd | ((uVar4 & 0x40) >> 6) << 1;
  DAT_00e2da = (byte)*(undefined2 *)((uint3)(DAT_0924d4 & 0x3fff) + 0xf0000) & 0xf;
  uVar1 = v_pedal_flags_a;
  if ((uVar1 & 0x800) != 0) {
    uVar1 = v_pedal_flags_b;
    v_pedal_flags_b = uVar1 & 0xefff;
  }
  return;
}


/* ---- disassembly ----
0d0b1c  mov [-r0],r9
0d0b1e  jnb 0xfd94.0x6,0x0d0b54
0d0b22  movb RL4,0xe2d9
0d0b26  cmpb RL4,#0x0
0d0b28  jmpr cc_NE,0x0d0b54
0d0b2a  bset 0xfd62.0xc
0d0b2c  mov r9,#0x10
0d0b30  mov r4,0xd206
0d0b34  cmp r4,0x1988
0d0b38  jmpr cc_NC,0x0d0b40
0d0b3a  mov r9,#0x11
0d0b3e  jmpr cc_UC,0x0d0b58
0d0b40  LAB_0d0b40: mov r4,0xd206
0d0b44  cmp r4,0x1986
0d0b48  jmpr cc_ULE,0x0d0b50
0d0b4a  mov r9,#0x12
0d0b4e  jmpr cc_UC,0x0d0b58
0d0b50  LAB_0d0b50: bclr 0xfd62.0xc
0d0b52  jmpr cc_UC,0x0d0b58
0d0b54  LAB_0d0b54: mov r9,#0x0
0d0b56  bclr 0xfd62.0xc
0d0b58  LAB_0d0b58: mov r4,#0x10
0d0b5c  and r4,r9
0d0b5e  shr r4,#0x4
0d0b60  mov r5,0x64d4
0d0b64  and r4,#0x1
0d0b66  shl r4,#0x4
0d0b68  mov r2,[r5]
0d0b6a  and r2,#0xffef
0d0b6e  or r2,r4
0d0b70  shr r4,#0x4
0d0b72  mov [r5],r2
0d0b74  cmp r4,#0x0
0d0b76  jmpr cc_EQ,0x0d0bb6
0d0b78  jmpr cc_UC,0x0d0b7a
0d0b7a  LAB_0d0b7a: mov r4,0x64d4
0d0b7e  mov r5,[r4]
0d0b80  jnb r5.0x9,0x0d0b94
0d0b84  jmpr cc_UC,0x0d0b86
0d0b86  LAB_0d0b86: mov r4,#0xf
0d0b88  and r4,r9
0d0b8a  cmp r4,#0x0
0d0b8c  jmpr cc_NE,0x0d0b94
0d0b8e  jmpr cc_UC,0x0d0b90
0d0b90  LAB_0d0b90: movb RL4,#0x0
0d0b92  jmpr cc_UC,0x0d0bb2
0d0b94  LAB_0d0b94: mov r4,#0x1
0d0b96  mov [-r0],r4
0d0b98  mov r12,#0x2c
0d0b9c  mov r13,r9
0d0b9e  movbz r14,0x173a
0d0ba2  movbz r15,0x1790
0d0ba6  calls 0x0ae28c
0d0baa  add r0,#0x2
0d0bac  movb RL4,#0x0
0d0bae  bmov r4.0x0,0xff10.0x6
0d0bb2  LAB_0d0bb2: movbs r4,RL4
0d0bb4  jmpr cc_UC,0x0d0bc2
0d0bb6  LAB_0d0bb6: mov r4,0x64d4
0d0bba  mov r5,[r4]
0d0bbc  shr r5,#0x8
0d0bbe  and r5,#0x1
0d0bc0  mov r4,r5
0d0bc2  LAB_0d0bc2: cmp r4,#0x0
0d0bc4  bmovn 0xff10.0x6,0xff10.0x3
0d0bc8  bmov 0xfd60.0xb,0xff10.0x6
0d0bcc  mov r4,0x64d4
0d0bd0  mov r5,[r4]
0d0bd2  shr r5,#0x4
0d0bd4  and r5,#0x1
0d0bd6  cmp r5,#0x0
0d0bd8  bmovn 0xff10.0x6,0xff10.0x3
0d0bdc  bmov 0xfd62.0x1,0xff10.0x6
0d0be0  mov r5,[r4]
0d0be2  and r5,#0xf
0d0be6  movb 0xe2da,RL5
0d0bea  jnb 0xfd60.0xb,0x0d0bf0
0d0bee  bclr 0xfd62.0xc
0d0bf0  LAB_0d0bf0: mov r9,[r0+]
0d0bf2  ret
*/
