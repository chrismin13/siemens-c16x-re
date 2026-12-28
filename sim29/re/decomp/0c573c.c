// FUN_0c573c @ 0c573c  (64 bytes)

void FUN_0c573c(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd50;
  uVar2 = DAT_00fd72;
  if (((((uVar2 & 0x100) == 0) && (uVar2 = DAT_00fd3a, (uVar2 & 0x100) == 0)) &&
      ((uVar3 & 0x100) == 0)) &&
     ((uVar3 = DAT_00fd78, (uVar3 & 2) == 0 && (bVar1 = DAT_00e2c0, bVar1 <= DAT_001cdd)))) {
    uVar3 = DAT_00fd4a;
    if ((((uVar3 & 8) == 0) && (uVar3 = DAT_00fd88, (uVar3 & 0x4000) == 0)) &&
       (uVar3 = DAT_00fdf6, (uVar3 & 0x200) == 0)) {
      uVar3 = DAT_00fdae;
      DAT_00fdae = uVar3 & 0xfdff;
    }
    else {
      uVar3 = DAT_00fdae;
      DAT_00fdae = uVar3 | 0x200;
    }
  }
  else {
    uVar3 = DAT_00fdae;
    DAT_00fdae = uVar3 | 0x200;
  }
  return;
}


/* ---- disassembly ----
0c573c  mov [-r0],r9
0c573e  jb 0xfd50.0x8,0x0c5746
0c5742  bset r9.0x0
0c5744  jmpr cc_UC,0x0c5748
0c5746  LAB_0c5746: bclr r9.0x0
0c5748  LAB_0c5748: jb 0xfd72.0x8,0x0c5776
0c574c  jb 0xfd3a.0x8,0x0c5776
0c5750  jnb r9.0x0,0x0c5776
0c5754  jb 0xfd78.0x1,0x0c5776
0c5758  movb RL4,0xe2c0
0c575c  cmpb RL4,0x1cdd
0c5760  jmpr cc_UGT,0x0c5776
0c5762  jb 0xfd4a.0x3,0x0c5772
0c5766  jb 0xfd88.0xe,0x0c5772
0c576a  jb 0xfdf6.0x9,0x0c5772
0c576e  bclr 0xfdae.0x9
0c5770  jmpr cc_UC,0x0c5778
0c5772  LAB_0c5772: bset 0xfdae.0x9
0c5774  jmpr cc_UC,0x0c5778
0c5776  LAB_0c5776: bset 0xfdae.0x9
0c5778  LAB_0c5778: mov r9,[r0+]
0c577a  rets
*/
