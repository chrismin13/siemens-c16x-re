// fuel_cyl_wallfilm_to_ticks @ 0d4ad6  (232 bytes)

/* Helper (0d4bd0/0d4d00): scales per-cyl wall-film fuel mass 0xD2CA[cyl] by rail corr 0xF6DE & flow
   0xF19DA and *0.75 -> signed T1 delta ticks 0xF8EA[cyl] */

void fuel_cyl_wallfilm_to_ticks(byte param_1)

{
  uint uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = c_fuel_inj_flow_fac;
  uVar2 = DAT_00f6de;
  uVar3 = lib_mul_u16_shrn_sat((&DAT_00d2ca)[param_1],uVar2,0xc);
  uVar1 = (uint)uVar3 * (uint)uVar4 >> 0xe;
  uVar4 = (ushort)uVar1;
  if ((short)(uVar1 >> 0x10) == 0) {
    uVar3 = (ushort)(uVar4 != 0xffff) << 1 | (ushort)(uVar4 == 0xffff) << 3;
  }
  else {
    uVar3 = 0;
  }
  if (!(bool)((byte)(uVar3 >> 3) | (byte)(uVar3 >> 1) & 1)) {
    uVar4 = 0xffff;
  }
  if ((short)uVar4 < 0x5555) {
    if ((short)uVar4 < -0x5555) {
      *(undefined2 *)(&UNK_00f8ea + (uint3)param_1 * 2) = 0x8000;
    }
    else if ((short)uVar4 < 0) {
      if ((short)uVar4 < 0) {
        *(ushort *)(&UNK_00f8ea + (uint3)param_1 * 2) =
             -((ushort)((uint)-uVar4 * 0xc000) >> 0xf | (short)((uint)-uVar4 * 0xc000 >> 0x10) << 1)
        ;
      }
    }
    else {
      *(ushort *)(&UNK_00f8ea + (uint3)param_1 * 2) =
           (ushort)((uint)uVar4 * 0xc000) >> 0xf | (short)((uint)uVar4 * 0xc000 >> 0x10) << 1;
    }
  }
  else {
    *(undefined2 *)(&UNK_00f8ea + (uint3)param_1 * 2) = 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0d4ad6  mov [-r0],r12
0d4ad8  mov [-r0],r9
0d4ada  mov [-r0],r8
0d4adc  mov [-r0],r7
0d4ade  mov [-r0],r6
0d4ae0  mov r6,0x19da
0d4ae4  movb RL4,[r0+#0x8]
0d4ae8  movbz r4,RL4
0d4aea  shl r4,#0x1
0d4aec  mov r12,[r4+#0xd2ca]
0d4af0  mov r13,0xf6de
0d4af4  mov r14,#0xc
0d4af6  calls 0x098cda
0d4afa  mov r7,r4
0d4afc  mov r8,r7
0d4afe  mulu r8,r6
0d4b00  mov r9,0xfe0c
0d4b04  mov r8,0xfe0e
0d4b08  mov r4,r9
0d4b0a  shr r8,#0xe
0d4b0c  shr r9,#0xe
0d4b0e  shl r4,#0x2
0d4b10  or r8,r4
0d4b12  cmp r9,#0x0
0d4b14  jmpr cc_NE,0x0d4b1a
0d4b16  cmp r8,#0xffff
0d4b1a  LAB_0d4b1a: jmpr cc_ULE,0x0d4b24
0d4b1c  jmpr cc_UC,0x0d4b1e
0d4b1e  LAB_0d4b1e: mov r7,#0xffff
0d4b22  jmpr cc_UC,0x0d4b26
0d4b24  LAB_0d4b24: mov r7,r8
0d4b26  LAB_0d4b26: mov r1,r7
0d4b28  cmp r1,#0x5554
0d4b2c  jmpr cc_SLE,0x0d4b40
0d4b2e  mov r4,#0x7fff
0d4b32  movb RL5,[r0+#0x8]
0d4b36  movbz r5,RL5
0d4b38  shl r5,#0x1
0d4b3a  mov [r5+#0xf8ea],r4
0d4b3e  jmpr cc_UC,0x0d4bb2
0d4b40  LAB_0d4b40: cmp r1,#0xaaab
0d4b44  jmpr cc_SGE,0x0d4b58
0d4b46  mov r4,#0x8000
0d4b4a  movb RL5,[r0+#0x8]
0d4b4e  movbz r5,RL5
0d4b50  shl r5,#0x1
0d4b52  mov [r5+#0xf8ea],r4
0d4b56  jmpr cc_UC,0x0d4bb2
0d4b58  LAB_0d4b58: cmp r1,#0x0
0d4b5a  jmpr cc_SLT,0x0d4b84
0d4b5c  mov r4,r7
0d4b5e  mov r2,#0xc000
0d4b62  mulu r4,r2
0d4b64  mov r5,0xfe0c
0d4b68  mov r4,0xfe0e
0d4b6c  mov r2,r5
0d4b6e  shr r4,#0xf
0d4b70  shr r5,#0xf
0d4b72  shl r2,#0x1
0d4b74  or r4,r2
0d4b76  movb RL5,[r0+#0x8]
0d4b7a  movbz r5,RL5
0d4b7c  shl r5,#0x1
0d4b7e  mov [r5+#0xf8ea],r4
0d4b82  jmpr cc_UC,0x0d4bb2
0d4b84  LAB_0d4b84: cmp r1,#0x0
0d4b86  jmpr cc_SGE,0x0d4bb2
0d4b88  mov r4,r7
0d4b8a  neg r4
0d4b8c  mov r2,#0xc000
0d4b90  mulu r4,r2
0d4b92  mov r5,0xfe0c
0d4b96  mov r4,0xfe0e
0d4b9a  mov r2,r5
0d4b9c  shr r4,#0xf
0d4b9e  shr r5,#0xf
0d4ba0  shl r2,#0x1
0d4ba2  or r4,r2
0d4ba4  neg r4
0d4ba6  movb RL5,[r0+#0x8]
0d4baa  movbz r5,RL5
0d4bac  shl r5,#0x1
0d4bae  mov [r5+#0xf8ea],r4
0d4bb2  LAB_0d4bb2: mov r6,[r0+]
0d4bb4  mov r7,[r0+]
0d4bb6  mov r8,[r0+]
0d4bb8  mov r9,[r0+]
0d4bba  add r0,#0x2
0d4bbc  rets
*/
