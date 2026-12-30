// lib_rt_mod_s32 @ 0df6e2  (184 bytes)

/* Tasking C166 runtime signed 32%32-bit modulo: R5:R4 = R5:R4 % R11:R10 */

short lib_rt_mod_s32(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  ushort in_r4;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  ushort in_r5;
  short sVar7;
  ushort uVar8;
  ushort in_r10;
  ushort uVar9;
  ushort in_r11;
  ushort local_2;
  
  local_2 = 0;
  if ((short)in_r5 < 0) {
    bVar1 = in_r4 != 0;
    in_r4 = -in_r4;
    in_r5 = -(ushort)bVar1 - in_r5;
    local_2 = 0xffff;
  }
  if ((short)in_r11 < 0) {
    bVar1 = in_r10 != 0;
    in_r10 = -in_r10;
    in_r11 = -(ushort)bVar1 - in_r11;
  }
  uVar4 = in_r4;
  uVar5 = in_r5;
  uVar9 = in_r10;
  uVar8 = in_r11;
  if (in_r11 == 0) {
    sVar6 = (short)(CONCAT22(in_r5 % in_r10,in_r4) % (uint)in_r10);
    sVar7 = 0;
  }
  else {
    do {
      uVar9 = uVar9 >> 1 | uVar8 << 0xf;
      uVar4 = uVar4 >> 1 | uVar5 << 0xf;
      uVar5 = uVar5 >> 1;
      uVar8 = uVar8 >> 1;
    } while (uVar8 != 0);
    uVar2 = CONCAT22(uVar5,uVar4) / (uint)uVar9;
    uVar4 = (short)uVar2 * in_r11;
    iVar3 = (uVar2 & 0xffff) * (uint)in_r10;
    uVar5 = (ushort)iVar3;
    uVar9 = (ushort)((uint)iVar3 >> 0x10);
    uVar8 = uVar4 + uVar9;
    if (((CARRY2(uVar4,uVar9)) || (in_r5 < uVar8)) || ((in_r5 <= uVar8 && (in_r4 < uVar5)))) {
      bVar1 = uVar5 < in_r11;
      uVar5 = uVar5 - in_r11;
      uVar8 = (uVar8 - in_r4) - (ushort)bVar1;
    }
    sVar6 = -(uVar5 - in_r5);
    sVar7 = -(ushort)(uVar5 - in_r5 != 0) - ((uVar8 - local_2) - (ushort)(uVar5 < in_r5));
  }
  if ((local_2 & 1) != 0) {
    sVar7 = -(ushort)(sVar6 != 0) - sVar7;
  }
  return sVar7;
}


/* ---- disassembly ----
0df6e2  sub r0,#0x2
0df6e4  mov [r0],0xff1c
0df6e8  or r5,r5
0df6ea  jmpr cc_SGE,0x0df702
0df6ec  neg r5
0df6ee  neg r4
0df6f0  subc r5,#0x0
0df6f2  mov [-r0],r5
0df6f4  mov r5,[r0+#0x2]
0df6f8  xor r5,0xff1e
0df6fc  mov [r0+#0x2],r5
0df700  mov r5,[r0+]
0df702  LAB_0df702: or r11,r11
0df704  jmpr cc_SGE,0x0df70c
0df706  neg r11
0df708  neg r10
0df70a  subc r11,#0x0
0df70c  LAB_0df70c: or r11,r11
0df70e  jmpr cc_NE,0x0df726
0df710  mov 0xfe0e,r5
0df714  divu r10
0df716  mov 0xfe0e,r4
0df71a  divlu r10
0df71c  mov r4,0xfe0c
0df720  mov r5,#0x0
0df722  mov r11,[r0+]
0df724  jmpr cc_UC,0x0df78e
0df726  LAB_0df726: mov [-r0],r5
0df728  mov [-r0],r4
0df72a  mov [-r0],r11
0df72c  mov [-r0],r10
0df72e  LAB_0df72e: shr r10,#0x1
0df730  bmov r10.0xf,r11.0x0
0df734  shr r11,#0x1
0df736  shr r4,#0x1
0df738  bmov r4.0xf,r5.0x0
0df73c  shr r5,#0x1
0df73e  or r11,r11
0df740  jmpr cc_NE,0x0df72e
0df742  mov 0xfe0c,r5
0df746  mov 0xfe0e,r4
0df74a  divlu r10
0df74c  mov r4,0xfe0e
0df750  mov r10,[r0+#0x2]
0df754  mulu r4,r10
0df756  mov r5,0xfe0e
0df75a  mov r10,[r0]
0df75c  mulu r4,r10
0df75e  mov r4,0xfe0e
0df762  add r5,0xfe0c
0df766  jmpr cc_C,0x0df77a
0df768  mov r10,[r0+#0x6]
0df76c  cmp r5,r10
0df76e  jmpr cc_UGT,0x0df77a
0df770  jmpr cc_C,0x0df780
0df772  mov r10,[r0+#0x4]
0df776  cmp r4,r10
0df778  jmpr cc_ULE,0x0df780
0df77a  LAB_0df77a: sub r4,[r0+]
0df77c  subc r5,[r0+]
0df77e  jmpr cc_UC,0x0df782
0df780  LAB_0df780: add r0,#0x4
0df782  LAB_0df782: sub r4,[r0+]
0df784  subc r5,[r0+]
0df786  neg r5
0df788  neg r4
0df78a  subc r5,#0x0
0df78c  mov r11,[r0+]
0df78e  LAB_0df78e: jnb r11.0x0,0x0df798
0df792  neg r5
0df794  neg r4
0df796  subc r5,#0x0
0df798  LAB_0df798: rets
*/
