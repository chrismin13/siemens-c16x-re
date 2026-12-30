// drv_isr_cc17_vss @ 0eede2  (274 bytes)

/* vec 0x31 CC17IC (PECC2=4, bank 0xFC36): VSS capture every 4 pulses on T8 -> 8-entry 32-bit period
   ring 0xF744..0xF763, pulse counter 0xF426 */

void drv_isr_cc17_vss(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  ushort in_r2;
  ushort uVar7;
  short unaff_r7;
  ushort unaff_r8;
  
  uVar6 = PSW;
  PSW = uVar6 & 0x7ff | 0xc800;
  PECC2 = 4;
  if (DAT_00f426 != -1) {
    DAT_00f426 = DAT_00f426 + '\x01';
  }
  if (DAT_00f428 == '\0') {
    sVar1 = CC17;
    if (sVar1 < 0) {
      sVar1 = T8;
      if (-1 - sVar1 < 0) {
        uVar2 = T8IC;
      }
    }
    else {
      sVar1 = v_sys_t8_ovf;
      uVar6 = CC2IC;
      if ((uVar6 & 0x80) == 0) {
        __atomic(3);
        uVar2 = v_sys_t1_ovf;
        sVar4 = v_sys_t1_ovf;
        if (sVar1 == sVar4) {
          uVar2 = T1IC;
        }
      }
    }
  }
  else {
    uVar6 = CC17;
    if ((short)uVar6 < 0) {
      uVar7 = v_sys_t8_ovf;
      sVar1 = T8;
      if ((-1 - sVar1 < 0) && (uVar3 = T8IC, (uVar3 & 0x80) == 0)) {
        sVar1 = v_sys_t8_ovf;
        uVar7 = sVar1 - 1;
      }
    }
    else {
      uVar7 = v_sys_t8_ovf;
      uVar3 = CC2IC;
      if ((uVar3 & 0x80) == 0) {
        __atomic(3);
        uVar3 = v_sys_t1_ovf;
        uVar5 = v_sys_t1_ovf;
        if (uVar7 == uVar5) {
          uVar3 = T1IC;
          if ((uVar3 & 0x80) != 0) {
            uVar7 = uVar7 + 1;
          }
        }
        else if (uVar7 == uVar5 || uVar7 < uVar3) {
          uVar7 = uVar7 + 1;
        }
      }
      else {
        uVar7 = uVar7 + 1;
      }
    }
    *(ushort *)((int3)&v_vss_period_ring + (uint3)unaff_r8) = uVar6 - in_r2;
    *(ushort *)((int3)&v_vss_period_ring + (uint3)(unaff_r8 + 2)) =
         (uVar7 - unaff_r7) - (ushort)(uVar6 < in_r2);
    sVar1 = CC17;
    if (sVar1 < 0) {
      sVar1 = T8;
      if (-1 - sVar1 < 0) {
        uVar2 = T8IC;
      }
    }
    else {
      sVar1 = v_sys_t8_ovf;
      uVar6 = CC2IC;
      if ((uVar6 & 0x80) == 0) {
        __atomic(3);
        uVar2 = v_sys_t1_ovf;
        sVar4 = v_sys_t1_ovf;
        if (sVar1 == sVar4) {
          uVar2 = T1IC;
        }
      }
    }
    DAT_00f428 = '\0';
  }
  DAT_00f428 = DAT_00f428 + '\x01';
  return;
}


/* ---- disassembly ----
0eede2  bfldh 0xff10,#0xf8,#0xc8
0eede6  scxt 0xfe10,#0xfc36
0eedea  nop
0eedec  mov 0xfec4,#0x4
0eedf0  movb RL1,0xf426
0eedf4  cmpb RL1,#0xff
0eedf8  jmpr cc_EQ,0x0eedfe
0eedfa  subb 0xf426,0xff1e
0eedfe  LAB_0eedfe: movb RL1,0xf428
0eee02  jmpr cc_NE,0x0eee48
0eee04  mov r2,0xfe62
0eee08  jmpr cc_N,0x0eee2e
0eee0a  extr #0x2
0eee0c  mov r7,0xf7c8
0eee10  jnb 0xff7c.0x7,0x0eee18
0eee14  add r7,#0x1
0eee16  jmpr cc_UC,0x0eee46
0eee18  LAB_0eee18: atomic #0x3
0eee1a  cmp r7,0xf7c6
0eee1e  jmpr cc_EQ,0x0eee26
0eee20  jmpr cc_UGT,0x0eee46
0eee22  add r7,#0x1
0eee24  jmpr cc_UC,0x0eee46
0eee26  LAB_0eee26: jnb 0xff9e.0x7,0x0eee46
0eee2a  add r7,#0x1
0eee2c  jmpr cc_UC,0x0eee46
0eee2e  LAB_0eee2e: mov r7,0xf7c8
0eee32  cmp 0xff1e,0xf052
0eee36  jmpr cc_NN,0x0eee46
0eee38  extr #0x2
0eee3a  jnb 0xf17c.0x7,0x0eee40
0eee3e  jmpr cc_UC,0x0eee46
0eee40  LAB_0eee40: mov r7,0xf7c8
0eee44  sub r7,#0x1
0eee46  LAB_0eee46: jmpr cc_UC,0x0eeeec
0eee48  LAB_0eee48: mov r5,0xfe62
0eee4c  jmpr cc_N,0x0eee72
0eee4e  extr #0x2
0eee50  mov r6,0xf7c8
0eee54  jnb 0xff7c.0x7,0x0eee5c
0eee58  add r6,#0x1
0eee5a  jmpr cc_UC,0x0eee8a
0eee5c  LAB_0eee5c: atomic #0x3
0eee5e  cmp r6,0xf7c6
0eee62  jmpr cc_EQ,0x0eee6a
0eee64  jmpr cc_UGT,0x0eee8a
0eee66  add r6,#0x1
0eee68  jmpr cc_UC,0x0eee8a
0eee6a  LAB_0eee6a: jnb 0xff9e.0x7,0x0eee8a
0eee6e  add r6,#0x1
0eee70  jmpr cc_UC,0x0eee8a
0eee72  LAB_0eee72: mov r6,0xf7c8
0eee76  cmp 0xff1e,0xf052
0eee7a  jmpr cc_NN,0x0eee8a
0eee7c  extr #0x2
0eee7e  jnb 0xf17c.0x7,0x0eee84
0eee82  jmpr cc_UC,0x0eee8a
0eee84  LAB_0eee84: mov r6,0xf7c8
0eee88  sub r6,#0x1
0eee8a  LAB_0eee8a: sub r5,r2
0eee8c  subc r6,r7
0eee8e  mov r11,r8
0eee90  mov [r11+#0xf744],r5
0eee94  add r11,#0x2
0eee96  mov [r11+#0xf744],r6
0eee9a  cmp r8,#0x1c
0eee9e  jmpr cc_EQ,0x0eeea4
0eeea0  add r8,#0x4
0eeea2  jmpr cc_UC,0x0eeea6
0eeea4  LAB_0eeea4: mov r8,#0x0
0eeea6  LAB_0eeea6: mov r2,0xfe62
0eeeaa  jmpr cc_N,0x0eeed0
0eeeac  extr #0x2
0eeeae  mov r7,0xf7c8
0eeeb2  jnb 0xff7c.0x7,0x0eeeba
0eeeb6  add r7,#0x1
0eeeb8  jmpr cc_UC,0x0eeee8
0eeeba  LAB_0eeeba: atomic #0x3
0eeebc  cmp r7,0xf7c6
0eeec0  jmpr cc_EQ,0x0eeec8
0eeec2  jmpr cc_UGT,0x0eeee8
0eeec4  add r7,#0x1
0eeec6  jmpr cc_UC,0x0eeee8
0eeec8  LAB_0eeec8: jnb 0xff9e.0x7,0x0eeee8
0eeecc  add r7,#0x1
0eeece  jmpr cc_UC,0x0eeee8
0eeed0  LAB_0eeed0: mov r7,0xf7c8
0eeed4  cmp 0xff1e,0xf052
0eeed8  jmpr cc_NN,0x0eeee8
0eeeda  extr #0x2
0eeedc  jnb 0xf17c.0x7,0x0eeee2
0eeee0  jmpr cc_UC,0x0eeee8
0eeee2  LAB_0eeee2: mov r7,0xf7c8
0eeee6  sub r7,#0x1
0eeee8  LAB_0eeee8: movb 0xf428,0xff1c
0eeeec  LAB_0eeeec: subb 0xf428,0xff1e
0eeef0  pop 0xfe10
0eeef2  reti
*/
