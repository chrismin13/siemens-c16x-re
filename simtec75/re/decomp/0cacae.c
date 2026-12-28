// misf_pwrdown_counts_save @ 0cacae  (104 bytes)

/* key-off hook: accumulates per-cyl misfire counts 0xE3F8[4] into NVM totals 0xE3E0[4] and peaks
   0xE3D8[4] */

void misf_pwrdown_counts_save(void)

{
  ushort *puVar1;
  ushort uVar2;
  undefined2 *puVar3;
  ushort uVar4;
  undefined2 uVar5;
  byte bVar6;
  
  bVar6 = 0;
  do {
    uVar4 = (ushort)bVar6 * 2;
    puVar3 = (undefined2 *)(uVar4 + 0xe3f8);
    uVar5 = lib_sub_sat_u16(*puVar3,(&DAT_00e400)[bVar6]);
    uVar5 = lib_add_sat_u16(*(undefined2 *)((int3)&v_misf_cyl_total + (uint3)uVar4),uVar5);
    *(undefined2 *)((int3)&v_misf_cyl_total + (uint3)uVar4) = uVar5;
    *(undefined2 *)((int3)&DAT_00e400 + (uint3)uVar4) =
         *(undefined2 *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000);
    uVar2 = *(ushort *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000);
    puVar1 = (ushort *)(uVar4 + 0xe3d8);
    if (uVar2 != *puVar1 && *puVar1 <= uVar2) {
      *(undefined2 *)((uint3)(uVar4 + 0xe3d8 & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000);
    }
    bVar6 = bVar6 + 1;
  } while (bVar6 < 4);
  return;
}


/* ---- disassembly ----
0cacae  mov [-r0],r6
0cacb0  sub r0,#0x4
0cacb2  movb RL6,#0x0
0cacb4  LAB_0cacb4: mov r12,#0xe3f8
0cacb8  movbz r13,RL6
0cacba  shl r13,#0x1
0cacbc  mov [r0],r13
0cacbe  add r12,r13
0cacc0  mov [r0+#0x2],r12
0cacc4  mov r12,[r12]
0cacc6  mov r14,r13
0cacc8  mov r13,[r14+#0xe400]
0caccc  calls 0x0a4eb2
0cacd0  mov r13,r4
0cacd2  mov r12,[r0]
0cacd4  mov r14,r12
0cacd6  mov r12,[r14+#0xe3e0]
0cacda  calls 0x0a42e6
0cacde  mov r12,[r0]
0cace0  mov [r12+#0xe3e0],r4
0cace4  mov r12,[r0+#0x2]
0cace8  mov r13,[r12]
0cacea  mov r14,[r0]
0cacec  mov [r14+#0xe400],r13
0cacf0  mov r12,[r0+#0x2]
0cacf4  mov r13,[r12]
0cacf6  mov r12,#0xe3d8
0cacfa  mov r14,[r0]
0cacfc  add r12,r14
0cacfe  mov r1,r12
0cad00  cmp r13,[r1]
0cad02  jmpr cc_ULE,0x0cad0a
0cad04  mov r13,[r0+#0x2]
0cad08  mov [r12],[r13]
0cad0a  LAB_0cad0a: addb RL6,#0x1
0cad0c  cmpb RL6,#0x4
0cad0e  jmpr cc_C,0x0cacb4
0cad10  add r0,#0x4
0cad12  mov r6,[r0+]
0cad14  rets
*/
