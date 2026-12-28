// diag_mem_range_check @ 0da386  (208 bytes)

/* WARNING: Removing unreachable block (ram,0x0da3d4) */
/* Checks the address of a $23 memory read (E746, length E744) against table 0x9148E (10-byte rows:
   start, end, needed access level, FF = end). The whole range must lie in one row, else NRC 31; too
   low an access level (F433) gives NRC 33. FD80.6 = a row was found. Readable: 0 to 3EFF, 3F00 to
   3FFF, 40000 to 43FFF, 70000 to 7FFFF, 88000 to 8FFFF, 90000 to EFFFF, C000 to CC80, CCFC to FFFF.
   Called from 0da2b8 */

char diag_mem_range_check(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 local_4;
  ushort local_2;
  
  v_eng_fc_flags = v_eng_fc_flags & 0xffbf;
  v_diag_nrc = 0x31;
  uVar4 = v_diag23_addr + 1;
  local_2 = (ushort)*(byte *)((uint3)(v_diag23_addr & 0x3fff) + 0x70000);
  v_diag23_addr = v_diag23_addr + 2;
  local_4 = CONCAT11(*(undefined1 *)((uint3)(uVar4 & 0x3fff) + 0x70000),
                     *(undefined1 *)((uint3)(v_diag23_addr & 0x3fff) + 0x70000));
  if (DAT_00e748 != '\0') {
    DAT_00e74a = 0x948e;
  }
  if (*(char *)((uint3)(DAT_00e74a + 9 & 0x3fff) + 0x70000) != -1) {
    do {
      uVar4 = *(ushort *)((uint3)(DAT_00e74a + 2 & 0x3fff) + 0x70000);
      if (local_2 < uVar4 ||
          local_2 == uVar4 && local_4 < *(ushort *)((uint3)(DAT_00e74a & 0x3fff) + 0x70000)) {
LAB_0da434:
        DAT_00e74a = DAT_00e74a + 10;
      }
      else {
        uVar4 = v_diag23_len - 1;
        uVar2 = local_4 + uVar4;
        uVar3 = local_2 + ((short)uVar4 >> 0xf) + (ushort)CARRY2(local_4,uVar4);
        uVar1 = *(ushort *)((uint3)(DAT_00e74a + 4 & 0x3fff) + 0x70000);
        uVar4 = *(ushort *)((uint3)(DAT_00e74a + 6 & 0x3fff) + 0x70000);
        if ((uVar3 - uVar4 != (ushort)(uVar2 < uVar1) || uVar2 != uVar1) &&
            (uVar4 <= uVar3 && (uVar3 != uVar4 || uVar2 >= uVar1))) goto LAB_0da434;
        v_eng_fc_flags = v_eng_fc_flags | 0x40;
        if ((*(byte *)((uint3)(DAT_00e74a + 8 & 0x3fff) + 0x70000) & v_diag_sec_state) == 0) {
          v_diag_nrc = 0x33;
        }
        else {
          v_diag_nrc = 0;
        }
      }
    } while ((*(char *)((uint3)(DAT_00e74a + 9 & 0x3fff) + 0x70000) != -1) &&
            ((v_eng_fc_flags & 0x40) == 0));
  }
  return DAT_00e748;
}


/* ---- disassembly ----
0da386  sub r0,#0x4
0da388  bclr 0xfd80.0x6
0da38a  movb RL1,#0x31
0da38e  movb 0xf435,RL1
0da392  movb RL2,#0x0
0da394  movb [r0+#0x3],RL2
0da398  mov r12,0xe746
0da39c  movb RL3,[r12+]
0da39e  mov 0xe746,r12
0da3a2  movb [r0+#0x2],RL3
0da3a6  mov r13,0xe746
0da3aa  movb RL4,[r13+]
0da3ac  mov 0xe746,r13
0da3b0  movb [r0+#0x1],RL4
0da3b4  movb [r0],[r13]
0da3b6  movb RL5,0xe748
0da3ba  jmpr cc_EQ,0x0da3c4
0da3bc  mov r12,#0x948e
0da3c0  mov 0xe74a,r12
0da3c4  LAB_0da3c4: mov r12,0xe74a
0da3c8  movb RL1,[r12+#0x9]
0da3cc  cmpb RL1,#0xff
0da3d0  jmpa cc_EQ,0x0da452
0da3d4  jb 0xfd80.0x6,0x0da452
0da3d8  LAB_0da3d8: mov r12,[r0]
0da3da  mov r13,[r0+#0x2]
0da3de  mov r14,0xe74a
0da3e2  mov r15,[r14+]
0da3e4  mov r1,[r14]
0da3e6  sub r12,r15
0da3e8  subc r13,r1
0da3ea  jmpr cc_C,0x0da434
0da3ec  mov r12,[r0]
0da3ee  mov r13,[r0+#0x2]
0da3f2  movbz r14,0xe744
0da3f6  sub r14,#0x1
0da3f8  mov r15,r14
0da3fa  ashr r15,#0xf
0da3fc  add r12,r14
0da3fe  addc r13,r15
0da400  mov r14,0xe74a
0da404  add r14,#0x4
0da406  mov r15,[r14+]
0da408  mov r1,[r14]
0da40a  sub r12,r15
0da40c  subc r13,r1
0da40e  jmpr cc_UGT,0x0da434
0da410  bset 0xfd80.0x6
0da412  mov r12,0xe74a
0da416  movb RL1,[r12+#0x8]
0da41a  movbz r13,RL1
0da41c  movbz r14,0xf433
0da420  and r13,r14
0da422  jmpr cc_EQ,0x0da42a
0da424  movb 0xf435,0xff1c
0da428  jmpr cc_UC,0x0da440
0da42a  LAB_0da42a: movb RL1,#0x33
0da42e  movb 0xf435,RL1
0da432  jmpr cc_UC,0x0da440
0da434  LAB_0da434: mov r12,0xe74a
0da438  add r12,#0xa
0da43c  mov 0xe74a,r12
0da440  LAB_0da440: mov r12,0xe74a
0da444  movb RL1,[r12+#0x9]
0da448  cmpb RL1,#0xff
0da44c  jmpr cc_EQ,0x0da452
0da44e  jnb 0xfd80.0x6,0x0da3d8
0da452  LAB_0da452: add r0,#0x4
0da454  rets
*/
