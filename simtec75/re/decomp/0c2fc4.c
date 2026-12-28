// lam_ltft_cell_blend @ 0c2fc4  (234 bytes)

/* segment task 0x15: weighted average of 4 multiplicative LTFT cells (0xF472..0xF478) via 8x8 maps
   0x75D6C..0x75E2C (rpm 0x7138C x load 0x7139E) -> blended LTFT 0xF470 (+0x10) */

void lam_ltft_cell_blend(void)

{
  short sVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined2 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  sVar1 = v_lam_obj_ptr;
  lib_axis_set_a_u16(0x138c,0x1c,v_rpm);
  lib_axis_set_b_u16(0x139e,0x1c,v_air_charge_pred);
  uVar2 = lib_split2d_u8(0x1d6c,0x1d);
  iVar8 = lib_mul_s16_u16_s32(*(undefined2 *)((uint3)(sVar1 + 0x12U & 0x3fff) + 0x70000),uVar2);
  uVar2 = lib_split2d_u8(0x1dac,0x1d);
  iVar9 = lib_mul_s16_u16_s32(*(undefined2 *)((uint3)(sVar1 + 0x14U & 0x3fff) + 0x70000),uVar2);
  uVar2 = lib_split2d_u8(0x1dec,0x1d);
  iVar10 = lib_mul_s16_u16_s32(*(undefined2 *)((uint3)(sVar1 + 0x16U & 0x3fff) + 0x70000),uVar2);
  uVar2 = lib_split2d_u8(0x1e2c,0x1d);
  iVar11 = lib_mul_s16_u16_s32(*(undefined2 *)((uint3)(sVar1 + 0x18U & 0x3fff) + 0x70000),uVar2);
  iVar11 = iVar8 + iVar9 + iVar10 + iVar11;
  uVar3 = lib_split2d_u8(0x1d6c,0x1d);
  uVar4 = lib_split2d_u8(0x1dac,0x1d);
  uVar5 = lib_split2d_u8(0x1dec,0x1d);
  uVar6 = lib_split2d_u8(0x1e2c,0x1d);
  uVar7 = lib_div_s32_s16_rnd_sat
                    ((short)iVar11,(short)((uint)iVar11 >> 0x10),
                     (uVar3 & 0xff) + (uVar4 & 0xff) + (uVar5 & 0xff) + (uVar6 & 0xff));
  *(undefined2 *)((uint3)(sVar1 + 0x10U & 0x3fff) + 0x70000) = uVar7;
  return;
}


/* ---- disassembly ----
0c2fc4  mov [-r0],r9
0c2fc6  mov [-r0],r8
0c2fc8  mov [-r0],r7
0c2fca  mov [-r0],r6
0c2fcc  mov r6,0xf5ec
0c2fd0  mov r12,#0x138c
0c2fd4  mov r13,#0x1c
0c2fd8  mov r14,0xe15a
0c2fdc  calls 0x0a30b6
0c2fe0  mov r12,#0x139e
0c2fe4  mov r13,#0x1c
0c2fe8  mov r14,0xd6de
0c2fec  calls 0x0a310a
0c2ff0  mov r12,#0x1d6c
0c2ff4  mov r13,#0x1d
0c2ff8  calls 0x0a31d8
0c2ffc  movbz r13,RL4
0c2ffe  mov r12,[r6+#0x12]
0c3002  calls 0x0a4a96
0c3006  mov r8,r4
0c3008  mov r9,r5
0c300a  mov r12,#0x1dac
0c300e  mov r13,#0x1d
0c3012  calls 0x0a31d8
0c3016  movbz r13,RL4
0c3018  mov r12,[r6+#0x14]
0c301c  calls 0x0a4a96
0c3020  add r8,r4
0c3022  addc r9,r5
0c3024  mov r12,#0x1dec
0c3028  mov r13,#0x1d
0c302c  calls 0x0a31d8
0c3030  movbz r13,RL4
0c3032  mov r12,[r6+#0x16]
0c3036  calls 0x0a4a96
0c303a  add r8,r4
0c303c  addc r9,r5
0c303e  mov r12,#0x1e2c
0c3042  mov r13,#0x1d
0c3046  calls 0x0a31d8
0c304a  movbz r13,RL4
0c304c  mov r12,[r6+#0x18]
0c3050  calls 0x0a4a96
0c3054  add r8,r4
0c3056  addc r9,r5
0c3058  mov r12,#0x1d6c
0c305c  mov r13,#0x1d
0c3060  calls 0x0a31d8
0c3064  movbz r7,RL4
0c3066  mov r12,#0x1dac
0c306a  mov r13,#0x1d
0c306e  calls 0x0a31d8
0c3072  movbz r12,RL4
0c3074  add r7,r12
0c3076  mov r12,#0x1dec
0c307a  mov r13,#0x1d
0c307e  calls 0x0a31d8
0c3082  movbz r12,RL4
0c3084  add r7,r12
0c3086  mov r12,#0x1e2c
0c308a  mov r13,#0x1d
0c308e  calls 0x0a31d8
0c3092  movbz r12,RL4
0c3094  add r7,r12
0c3096  mov r12,r8
0c3098  mov r13,r9
0c309a  mov r14,r7
0c309c  calls 0x0a4400
0c30a0  mov [r6+#0x10],r4
0c30a4  mov r6,[r0+]
0c30a6  mov r7,[r0+]
0c30a8  mov r8,[r0+]
0c30aa  mov r9,[r0+]
0c30ac  rets
*/
