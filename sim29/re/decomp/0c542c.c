// FUN_0c542c @ 0c542c  (66 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0c542c(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = DAT_00d008;
  uVar2 = DAT_00fdae;
  if ((uVar2 & 1) == 0) {
    *(undefined2 *)(uint3)(sVar1 + 0x44) = *(undefined2 *)(uint3)(sVar1 + 8);
  }
  else {
    uVar2 = FUN_09905a(*(undefined2 *)(uint3)(sVar1 + 8U),*(undefined2 *)(uint3)(sVar1 + 0x44U));
    if (uVar2 < _DAT_001b18) {
      uVar2 = DAT_00fdae;
      DAT_00fdae = uVar2 | 0x20;
    }
    else {
      uVar2 = DAT_00fdae;
      DAT_00fdae = uVar2 & 0xffdf;
      *(undefined2 *)(uint3)(sVar1 + 0x44U) = *(undefined2 *)(uint3)(sVar1 + 8U);
    }
  }
  return;
}


/* ---- disassembly ----
0c542c  mov [-r0],r9
0c542e  mov [-r0],r7
0c5430  mov [-r0],r6
0c5432  mov r9,0xd008
0c5436  jnb 0xfdae.0x0,0x0c545e
0c543a  mov r6,r9
0c543c  add r6,#0x8
0c5440  mov r12,[r6]
0c5442  mov r7,r9
0c5444  add r7,#0x44
0c5448  mov r13,[r7]
0c544a  calls 0x09905a
0c544e  cmp r4,0x1b18
0c5452  jmpr cc_NC,0x0c5458
0c5454  bset 0xfdae.0x5
0c5456  jmpr cc_UC,0x0c5466
0c5458  LAB_0c5458: bclr 0xfdae.0x5
0c545a  mov [r7],[r6]
0c545c  jmpr cc_UC,0x0c5466
0c545e  LAB_0c545e: mov r4,[r9+#0x8]
0c5462  mov [r9+#0x44],r4
0c5466  LAB_0c5466: mov r6,[r0+]
0c5468  mov r7,[r0+]
0c546a  mov r9,[r0+]
0c546c  rets
*/
