// FUN_0c6918 @ 0c6918  (334 bytes)

/* WARNING: Removing unreachable block (ram,0x0c698a) */
/* WARNING: Removing unreachable block (ram,0x0c6b56) */

void FUN_0c6918(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  char cVar4;
  byte bVar5;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    FUN_0c6c26();
  }
  uVar1 = DAT_00fd36;
  if (((uVar1 & 1) != 0) && (uVar1 = DAT_00fd4c, (uVar1 & 2) == 0)) {
    uVar1 = DAT_00fd4c;
    DAT_00fd4c = uVar1 | 2;
    DAT_00d03a = 0;
    DAT_00d03d = 0;
    DAT_00d040 = 0;
    DAT_00d03f = 0;
    DAT_00d03e = 0;
    DAT_00d03c = 0;
    bVar3 = DAT_00d03c;
    DAT_00f7c0 = (short)((uint)bVar3 * 12000000 >> 0x10);
    uVar1 = DAT_00fd4a;
    DAT_00fd4a = uVar1 & 0x7fff;
  }
  uVar1 = DAT_00fdaa;
  if (((uVar1 & 0x1000) != 0) || (uVar1 = DAT_00fd30, (uVar1 & 0x8000) != 0)) {
    cVar4 = DAT_00d03d;
    if (cVar4 != -1) {
      cVar4 = DAT_00d03d;
      DAT_00d03d = cVar4 + '\x01';
    }
    uVar1 = DAT_00fd4a;
    if ((uVar1 & 0x8000) == 0) {
      bVar3 = DAT_00e382;
      if (DAT_00215a < bVar3) {
        DAT_00d03a = 5;
      }
      else {
        uVar1 = DAT_00d03a;
        if (uVar1 < 6) {
                    /* WARNING: Could not emulate address calculation at 0x0c69c4 */
                    /* WARNING: Treating indirect jump as call */
          (*(code *)((uint3)*(ushort *)(uVar1 * 2 + 0x73c0 & 0x3fff) | 0xc0000))();
          return;
        }
        DAT_00d03a = 2;
      }
      sVar2 = DAT_00d03a;
      if (sVar2 - 1U < 5) {
                    /* WARNING: Could not emulate address calculation at 0x0c6a60 */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)((uint3)*(ushort *)((sVar2 - 1U) * 2 + 0x73cc & 0x3fff) | 0xc0000))();
        return;
      }
      DAT_00d03a = 2;
    }
    else {
      DAT_00d03a = 0;
      DAT_00d03d = 0;
      DAT_00d03e = 0;
      DAT_00d03f = 0;
      DAT_00d040 = 0;
    }
    cVar4 = DAT_00d040;
    if (cVar4 == '\0') {
      bVar3 = DAT_00d03e;
      if (DAT_0020fe < bVar3) {
        bVar3 = DAT_00d03f;
        if (bVar3 < DAT_001e92) {
          cVar4 = DAT_00d03f;
          DAT_00d03f = cVar4 + '\x01';
        }
        else {
          cVar4 = DAT_00d040;
          DAT_00d040 = cVar4 + '\x01';
          DAT_00d03f = 0;
          DAT_00d03e = DAT_0020fa;
        }
      }
      else {
        DAT_00d03f = 0;
      }
    }
    else {
      bVar3 = DAT_00d040;
      if (bVar3 < DAT_001e91) {
        cVar4 = DAT_00d040;
        DAT_00d040 = cVar4 + '\x01';
        bVar3 = DAT_00d03e;
        bVar5 = DAT_0020fa;
        if (bVar3 < DAT_0020fa) {
          bVar5 = DAT_00d03e;
        }
        DAT_00d03e = bVar5;
      }
      else {
        DAT_00d040 = 0;
      }
    }
    FUN_0c6bb2();
  }
  return;
}


/* ---- disassembly ----
0c6918  mov [-r0],r9
0c691a  mov [-r0],r8
0c691c  mov [-r0],r7
0c691e  mov [-r0],r6
0c6920  jnb 0xfdaa.0xc,0x0c6928
0c6924  calla cc_UC,0x0c6c26
0c6928  LAB_0c6928: jnb 0xfd36.0x0,0x0c6964
0c692c  jb 0xfd4c.0x1,0x0c6964
0c6930  bset 0xfd4c.0x1
0c6932  mov 0xd03a,0xff1c
0c6936  movb 0xd03d,0xff1c
0c693a  movb 0xd040,0xff1c
0c693e  movb 0xd03f,0xff1c
0c6942  movb 0xd03e,0xff1c
0c6946  movb 0xd03c,0xff1c
0c694a  movbz r4,0xd03c
0c694e  shl r4,#0x8
0c6950  mov r2,#0xb71b
0c6954  mulu r4,r2
0c6956  mov r5,0xfe0c
0c695a  mov r4,0xfe0e
0c695e  mov 0xf7c0,0xfe0c
0c6962  bclr 0xfd4a.0xf
0c6964  LAB_0c6964: jb 0xfdaa.0xc,0x0c6970
0c6968  jb 0xfd30.0xf,0x0c6970
0c696c  jmpa cc_UC,0x0c6b5e
0c6970  LAB_0c6970: movb RL6,#0x0
0c6972  LAB_0c6972: mov r9,#0xd03a
0c6976  mov r8,r9
0c6978  add r8,#0x3
0c697a  movb RL4,[r8]
0c697c  cmpb RL4,#0xff
0c6980  jmpr cc_NC,0x0c6988
0c6982  movb RL4,[r8]
0c6984  addb RL4,#0x1
0c6986  movb [r8],RL4
0c6988  LAB_0c6988: cmpb RL6,#0x0
0c698a  jmpr cc_NE,0x0c69a8
0c698c  jnb 0xfd4a.0xf,0x0c69a8
0c6990  mov r4,#0x0
0c6992  mov [r9],r4
0c6994  movb RL4,#0x0
0c6996  movb [r8],RL4
0c6998  movb [r9+#0x4],RL4
0c699c  movb [r9+#0x5],RL4
0c69a0  movb [r9+#0x6],RL4
0c69a4  jmpa cc_UC,0x0c6ae4
0c69a8  LAB_0c69a8: movb RL4,0xe382
0c69ac  cmpb RL4,0x215a
0c69b0  jmpr cc_ULE,0x0c69b8
0c69b2  mov r4,#0x5
0c69b4  mov [r9],r4
0c69b6  jmpr cc_UC,0x0c6a52
0c69b8  LAB_0c69b8: mov r4,[r9]
0c69ba  cmp r4,#0x5
0c69bc  jmpr cc_UGT,0x0c6a4e
0c69be  shl r4,#0x1
0c69c0  add r4,#0x73c0
0c69c4  mov r4,[r4]
0c69c6  jmpi cc_UC,[r4]
0c6a4e  LAB_0c6a4e: mov r4,#0x2
0c6a50  mov [r9],r4
0c6a52  LAB_0c6a52: mov r4,[r9]
0c6a54  sub r4,#0x1
0c6a56  cmp r4,#0x4
0c6a58  jmpr cc_UGT,0x0c6ae0
0c6a5a  shl r4,#0x1
0c6a5c  add r4,#0x73cc
0c6a60  mov r4,[r4]
0c6a62  jmpi cc_UC,[r4]
0c6ae0  LAB_0c6ae0: mov r4,#0x2
0c6ae2  mov [r9],r4
0c6ae4  LAB_0c6ae4: mov r8,r9
0c6ae6  add r8,#0x6
0c6ae8  movb RL4,[r8]
0c6aea  cmpb RL4,#0x0
0c6aec  jmpr cc_EQ,0x0c6b1c
0c6aee  movb RL4,[r8]
0c6af0  cmpb RL4,0x1e91
0c6af4  jmpr cc_NC,0x0c6b16
0c6af6  movb RL4,[r8]
0c6af8  addb RL4,#0x1
0c6afa  movb [r8],RL4
0c6afc  mov r1,r9
0c6afe  add r1,#0x4
0c6b00  movb RL4,[r1]
0c6b02  cmpb RL4,0x20fa
0c6b06  jmpr cc_NC,0x0c6b0e
0c6b08  jmpr cc_UC,0x0c6b0a
0c6b0a  LAB_0c6b0a: movb RL4,[r1]
0c6b0c  jmpr cc_UC,0x0c6b12
0c6b0e  LAB_0c6b0e: movb RL4,0x20fa
0c6b12  LAB_0c6b12: movb [r1],RL4
0c6b14  jmpr cc_UC,0x0c6b52
0c6b16  LAB_0c6b16: movb RL4,#0x0
0c6b18  movb [r8],RL4
0c6b1a  jmpr cc_UC,0x0c6b52
0c6b1c  LAB_0c6b1c: mov r1,r9
0c6b1e  add r1,#0x4
0c6b20  movb RL4,[r1]
0c6b22  cmpb RL4,0x20fe
0c6b26  jmpr cc_ULE,0x0c6b4c
0c6b28  mov r2,r9
0c6b2a  add r2,#0x5
0c6b2c  movb RL4,[r2]
0c6b2e  cmpb RL4,0x1e92
0c6b32  jmpr cc_NC,0x0c6b3c
0c6b34  movb RL4,[r2]
0c6b36  addb RL4,#0x1
0c6b38  movb [r2],RL4
0c6b3a  jmpr cc_UC,0x0c6b52
0c6b3c  LAB_0c6b3c: movb RL4,[r8]
0c6b3e  addb RL4,#0x1
0c6b40  movb [r8],RL4
0c6b42  movb RL4,#0x0
0c6b44  movb [r2],RL4
0c6b46  movb [r1],0x20fa
0c6b4a  jmpr cc_UC,0x0c6b52
0c6b4c  LAB_0c6b4c: movb RL4,#0x0
0c6b4e  movb [r9+#0x5],RL4
0c6b52  LAB_0c6b52: addb RL6,#0x1
0c6b54  cmpb RL6,#0x1
0c6b56  jmpa cc_C,0x0c6972
0c6b5a  calla cc_UC,0x0c6bb2
0c6b5e  LAB_0c6b5e: mov r6,[r0+]
0c6b60  mov r7,[r0+]
0c6b62  mov r8,[r0+]
0c6b64  mov r9,[r0+]
0c6b66  rets
*/
