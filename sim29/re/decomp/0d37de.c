// FUN_0d37de @ 0d37de  (56 bytes)

void FUN_0d37de(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = DAT_00fd5e;
  if (((((uVar2 & 0x4000) == 0) && (uVar2 = DAT_00fd30, (uVar2 & 0x2000) == 0)) &&
      (uVar2 = DAT_00fd30, (uVar2 & 0x200) == 0)) && (uVar2 = DAT_00fd30, (uVar2 & 0x100) == 0)) {
    uVar3 = DAT_00d290;
    uVar3 = FUN_09854e(uVar3,1);
    DAT_00d290 = uVar3;
  }
  cVar1 = DAT_00e314;
  if ((byte)(cVar1 - 2U) < 6) {
                    /* WARNING: Could not emulate address calculation at 0x0d3810 */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)((ushort)(byte)(cVar1 - 2U) * 2 + 0x78c6 & 0x3fff) | 0xd0000))();
    return;
  }
  return;
}


/* ---- disassembly ----
0d37de  jb 0xfd5e.0xe,0x0d37fc
0d37e2  jb 0xfd30.0xd,0x0d37fc
0d37e6  jb 0xfd30.0x9,0x0d37fc
0d37ea  jb 0xfd30.0x8,0x0d37fc
0d37ee  mov r12,0xd290
0d37f2  mov r13,#0x1
0d37f4  calls 0x09854e
0d37f8  mov 0xd290,r4
0d37fc  LAB_0d37fc: movb RL4,0xe314
0d3800  subb RL4,#0x2
0d3802  cmpb RL4,#0x5
0d3804  jmpa cc_UGT,0x0d3928
0d3808  movbz r4,RL4
0d380a  shl r4,#0x1
0d380c  add r4,#0x78c6
0d3810  mov r4,[r4]
0d3812  jmpi cc_UC,[r4]
0d3928  LAB_0d3928: rets
*/
