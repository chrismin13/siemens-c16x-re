// io_odrv_diag_mask_update @ 0e600e  (216 bytes)

/* Computes valid-diagnosis channel masks v_odrvA_diag_mask (0xF868) and v_odrvB_diag_mask (0xF87E)
   from 24-ms supply-voltage shift registers 0xF848..0xF856 (ch11 & ch14 > 0xD4/0x162) */

short io_odrv_diag_mask_update(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  short sVar4;
  
  sVar4 = DAT_00f848;
  uVar1 = DAT_00f84a;
  if ((uVar1 & 0xff) - 0xff == (ushort)(sVar4 != -1) && sVar4 == -1) {
    sVar4 = DAT_00f84c;
    uVar1 = DAT_00f84e;
    if ((uVar1 & 0xff) - 0xff == (ushort)(sVar4 != -1) && sVar4 == -1) {
      uVar1 = DAT_00f868;
      DAT_00f868 = uVar1 | 0x202;
    }
    else {
      uVar3 = DAT_00f87e;
      DAT_00f87e = uVar3;
      uVar1 = DAT_00f868;
      DAT_00f868 = uVar1 | 0x202;
    }
  }
  else {
    uVar3 = DAT_00f87e;
    DAT_00f87e = uVar3;
    uVar1 = DAT_00f868;
    DAT_00f868 = uVar1 & 0xfdfd;
  }
  sVar2 = DAT_00f850;
  uVar1 = DAT_00f852;
  sVar4 = ((uVar1 & 0xff) - 0xff) - (ushort)(sVar2 != -1);
  if (sVar4 == 0 && sVar2 == -1) {
    sVar2 = DAT_00f854;
    uVar1 = DAT_00f856;
    sVar4 = ((uVar1 & 0xff) - 0xff) - (ushort)(sVar2 != -1);
    if (sVar4 == 0 && sVar2 == -1) {
      uVar1 = DAT_00f87e;
      DAT_00f87e = uVar1 | 5;
      uVar1 = DAT_00f868;
      DAT_00f868 = uVar1 | 0xfd7d;
      return sVar4;
    }
    uVar1 = DAT_00f87e;
    DAT_00f87e = uVar1 & 0xfffa;
    uVar1 = DAT_00f868;
    DAT_00f868 = uVar1 & 0x57aa | 0x5528;
    return sVar4;
  }
  uVar1 = DAT_00f87e;
  DAT_00f87e = uVar1 & 0xfffa;
  uVar1 = DAT_00f868;
  DAT_00f868 = uVar1 & 0x282;
  return sVar4;
}


/* ---- disassembly ----
0e600e  mov r4,0xf848
0e6012  mov r5,0xf84a
0e6016  and r4,#0xffff
0e601a  and r5,#0xff
0e601e  sub r4,#0xffff
0e6022  subc r5,#0xff
0e6026  jmpr cc_EQ,0x0e603a
0e6028  mov r4,#0xffff
0e602c  and 0xf87e,r4
0e6030  mov r4,#0xfdfd
0e6034  and 0xf868,r4
0e6038  jmpr cc_UC,0x0e6076
0e603a  LAB_0e603a: mov r4,0xf84c
0e603e  mov r5,0xf84e
0e6042  and r4,#0xffff
0e6046  and r5,#0xff
0e604a  sub r4,#0xffff
0e604e  subc r5,#0xff
0e6052  jmpr cc_EQ,0x0e606e
0e6054  mov r4,#0xffff
0e6058  and 0xf87e,r4
0e605c  mov r4,0xf868
0e6060  and r4,#0xffff
0e6064  or r4,#0x202
0e6068  mov 0xf868,r4
0e606c  jmpr cc_UC,0x0e6076
0e606e  LAB_0e606e: mov r4,#0x202
0e6072  or 0xf868,r4
0e6076  LAB_0e6076: mov r4,0xf850
0e607a  mov r5,0xf852
0e607e  and r4,#0xffff
0e6082  and r5,#0xff
0e6086  sub r4,#0xffff
0e608a  subc r5,#0xff
0e608e  jmpr cc_EQ,0x0e60a2
0e6090  mov r4,#0xfffa
0e6094  and 0xf87e,r4
0e6098  mov r4,#0x282
0e609c  and 0xf868,r4
0e60a0  rets
0e60a2  LAB_0e60a2: mov r4,0xf854
0e60a6  mov r5,0xf856
0e60aa  and r4,#0xffff
0e60ae  and r5,#0xff
0e60b2  sub r4,#0xffff
0e60b6  subc r5,#0xff
0e60ba  jmpr cc_EQ,0x0e60d6
0e60bc  mov r4,#0xfffa
0e60c0  and 0xf87e,r4
0e60c4  mov r4,0xf868
0e60c8  and r4,#0x57aa
0e60cc  or r4,#0x5528
0e60d0  mov 0xf868,r4
0e60d4  rets
0e60d6  LAB_0e60d6: mov r4,#0x5
0e60d8  or 0xf87e,r4
0e60dc  mov r4,#0xfd7d
0e60e0  or 0xf868,r4
0e60e4  rets
*/
