// fuel_cyl_wallfilm_seg @ 0d4bd0  (304 bytes)

/* Segment (task 0x0B 0d2776) per-cylinder fuel-cut wall-wetting compensation (cyl 0..3): tracks
   fuel-cut mask 0xF54A, decays/recharges per-cyl puddle 0xD2D2[cyl] & extra mass 0xD2CA[cyl] (map
   93942), calls 0d4ad6 */

void fuel_cyl_wallfilm_seg(byte param_1)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  undefined2 uVar5;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) != 0) {
    DAT_00e323 = DAT_00f54a;
    DAT_00e325 = (char)(1 << (ushort)param_1);
    bVar3 = DAT_00e322;
    if (((ushort)bVar3 & 1 << (ushort)param_1 & 0xffU) == 0) {
      bVar3 = DAT_00e323;
      bVar4 = DAT_00e325;
      if ((bVar3 & bVar4) == 0) {
        uVar1 = (ushort)param_1 * 2 + 0xd2d2;
        uVar5 = lib_sub_sat_u16(*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000),DAT_0f1be8);
        *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar5;
      }
      else {
        uVar5 = v_fuel_mass_base;
        uVar5 = lib_mul_u16_shr16_dup(uVar5,(ushort)DAT_0f19d9 << 7);
        uVar5 = lib_sub_sat_u16(uVar5,(&DAT_00d2d2)[param_1]);
        uVar5 = lib_mul_u16_u8_shr8(uVar5,DAT_0f19d7);
        (&DAT_00d2ca)[param_1] = uVar5;
        fuel_cyl_wallfilm_to_ticks(param_1);
        bVar4 = DAT_00e325;
        bVar3 = DAT_00e322;
        DAT_00e322 = bVar3 | bVar4;
      }
    }
    else {
      bVar3 = DAT_00e323;
      bVar4 = DAT_00e325;
      if ((bVar3 & bVar4) == 0) {
        bVar4 = DAT_00e325;
        bVar3 = DAT_00e324;
        DAT_00e324 = bVar3 | bVar4;
        uVar5 = v_fuel_mass_base;
        uVar5 = lib_mul_u16_shr16_dup(uVar5,(ushort)DAT_0f19d8 << 7);
        (&DAT_00d2d2)[param_1] = uVar5;
        bVar4 = DAT_00e325;
        bVar3 = DAT_00e322;
        DAT_00e322 = bVar3 & ~bVar4;
      }
      else {
        bVar3 = DAT_00e324;
        bVar4 = DAT_00e325;
        if ((bVar3 & bVar4) == 0) {
          (&DAT_00d2ca)[param_1] = 0;
        }
        else {
          uVar2 = v_rpm_u8;
          uVar5 = lib_step1d_u16_x8(0x7942,uVar2);
          uVar1 = (ushort)param_1 * 2 + 0xd2ca;
          uVar5 = lib_sub_sat_u16(*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000),uVar5);
          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar5;
          if (*(short *)((uint3)(uVar1 & 0x3fff) + 0xf0000) == 0) {
            bVar4 = DAT_00e325;
            bVar3 = DAT_00e324;
            DAT_00e324 = bVar3 & ~bVar4;
          }
        }
        fuel_cyl_wallfilm_to_ticks(param_1);
      }
    }
  }
  return;
}


/* ---- disassembly ----
0d4bd0  mov [-r0],r9
0d4bd2  mov [-r0],r6
0d4bd4  sub r0,#0x2
0d4bd6  mov r6,r12
0d4bd8  jb 0xfd30.0xf,0x0d4be0
0d4bdc  jmpa cc_UC,0x0d4cf8
0d4be0  LAB_0d4be0: movb RL4,0xf54a
0d4be4  movb 0xe323,RL4
0d4be8  movbz r4,RL6
0d4bea  mov r5,#0x1
0d4bec  shl r5,r4
0d4bee  movb 0xe325,RL5
0d4bf2  movbz r4,0xe322
0d4bf6  movbz r5,RL5
0d4bf8  and r4,r5
0d4bfa  cmp r4,#0x0
0d4bfc  jmpr cc_EQ,0x0d4c7c
0d4bfe  movbz r4,0xe323
0d4c02  movbz r5,0xe325
0d4c06  and r4,r5
0d4c08  cmp r4,#0x0
0d4c0a  jmpr cc_EQ,0x0d4c52
0d4c0c  movbz r4,0xe324
0d4c10  movbz r5,0xe325
0d4c14  and r4,r5
0d4c16  cmp r4,#0x0
0d4c18  jmpr cc_EQ,0x0d4ce8
0d4c1a  mov r12,#0x7942
0d4c1e  movbz r13,0xe2c0
0d4c22  calls 0x098332
0d4c26  mov r13,r4
0d4c28  mov r4,#0xd2ca
0d4c2c  movbz r5,RL6
0d4c2e  shl r5,#0x1
0d4c30  add r4,r5
0d4c32  mov [r0],r4
0d4c34  mov r12,[r4]
0d4c36  calls 0x09909e
0d4c3a  mov r5,[r0]
0d4c3c  mov [r5],r4
0d4c3e  mov r4,[r0]
0d4c40  mov r5,[r4]
0d4c42  cmp r5,#0x0
0d4c44  jmpr cc_NE,0x0d4cf2
0d4c46  movb RL4,0xe325
0d4c4a  cplb RL4
0d4c4c  andb 0xe324,RL4
0d4c50  jmpr cc_UC,0x0d4cf2
0d4c52  LAB_0d4c52: movb RL4,0xe325
0d4c56  orb 0xe324,RL4
0d4c5a  mov r12,0xd102
0d4c5e  movbz r13,0x19d8
0d4c62  shl r13,#0x7
0d4c64  calls 0x098d92
0d4c68  movbz r5,RL6
0d4c6a  shl r5,#0x1
0d4c6c  mov [r5+#0xd2d2],r4
0d4c70  movb RL4,0xe325
0d4c74  cplb RL4
0d4c76  andb 0xe322,RL4
0d4c7a  jmpr cc_UC,0x0d4cf8
0d4c7c  LAB_0d4c7c: movbz r4,0xe323
0d4c80  movbz r5,0xe325
0d4c84  and r4,r5
0d4c86  cmp r4,#0x0
0d4c88  jmpr cc_EQ,0x0d4ccc
0d4c8a  mov r12,0xd102
0d4c8e  movbz r13,0x19d9
0d4c92  shl r13,#0x7
0d4c94  calls 0x098d92
0d4c98  mov r9,r4
0d4c9a  mov r12,r9
0d4c9c  movbz r4,RL6
0d4c9e  shl r4,#0x1
0d4ca0  mov r13,[r4+#0xd2d2]
0d4ca4  calls 0x09909e
0d4ca8  mov r9,r4
0d4caa  mov r12,r9
0d4cac  movbz r13,0x19d7
0d4cb0  calls 0x098bee
0d4cb4  movbz r5,RL6
0d4cb6  shl r5,#0x1
0d4cb8  mov [r5+#0xd2ca],r4
0d4cbc  movbz r12,RL6
0d4cbe  calls 0x0d4ad6
0d4cc2  movb RL4,0xe325
0d4cc6  orb 0xe322,RL4
0d4cca  jmpr cc_UC,0x0d4cf8
0d4ccc  LAB_0d4ccc: mov r4,#0xd2d2
0d4cd0  movbz r5,RL6
0d4cd2  shl r5,#0x1
0d4cd4  add r4,r5
0d4cd6  mov [r0],r4
0d4cd8  mov r12,[r4]
0d4cda  mov r13,0x1be8
0d4cde  calls 0x09909e
0d4ce2  mov r5,[r0]
0d4ce4  mov [r5],r4
0d4ce6  jmpr cc_UC,0x0d4cf8
0d4ce8  LAB_0d4ce8: mov r4,#0x0
0d4cea  movbz r5,RL6
0d4cec  shl r5,#0x1
0d4cee  mov [r5+#0xd2ca],r4
0d4cf2  LAB_0d4cf2: movbz r12,RL6
0d4cf4  calls 0x0d4ad6
0d4cf8  LAB_0d4cf8: add r0,#0x2
0d4cfa  mov r6,[r0+]
0d4cfc  mov r9,[r0+]
0d4cfe  rets
*/
