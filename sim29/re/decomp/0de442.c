// diag_ram_dl_crc16 @ 0de442  (170 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* bit-by-bit reflected CRC-16 (poly 0xA001, seed 0x202014) over uploaded RAM loader range
   [0x202004..0x202008] with SRVWDT */

undefined4 diag_ram_dl_crc16(void)

{
  bool bVar1;
  ushort uVar2;
  undefined1 uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar6 = (_DAT_202006 + 1) - (ushort)(_DAT_202004 != 0xffff);
  uVar2 = _DAT_202004;
  uVar4 = _DAT_202006;
  uVar7 = _DAT_202014;
  if (uVar6 == 0 && _DAT_202004 + 1 == 0) {
    uVar3 = 1;
    uVar2 = _DAT_202004 + 1;
  }
  else {
    while (uVar4 - _DAT_20200a == (ushort)(uVar2 < _DAT_202008) && uVar2 == _DAT_202008 ||
           (uVar4 < _DAT_20200a || uVar4 == _DAT_20200a && uVar2 < _DAT_202008)) {
      uVar5 = (ushort)*(byte *)((uint3)uVar2 + (uint3)uVar4 * 0x10000);
      uVar6 = 0;
      do {
        if (((uVar7 ^ uVar5) & 1) == 0) {
          uVar7 = uVar7 >> 1;
        }
        else {
          uVar7 = uVar7 >> 1 ^ 0xa001;
        }
        uVar5 = (short)uVar5 >> 1;
        uVar6 = uVar6 + 1;
      } while (uVar6 < 8);
      bVar1 = 0xfffe < uVar2;
      __service_watchdog();
      uVar2 = uVar2 + 1;
      uVar4 = uVar4 + bVar1;
    }
    uVar2 = _DAT_202008;
    uVar6 = _DAT_20200a;
    if (uVar7 == _DAT_202000) {
      uVar3 = 0;
    }
    else {
      uVar3 = 1;
    }
  }
  return CONCAT22(uVar6,CONCAT11((char)(uVar2 >> 8),uVar3));
}


/* ---- disassembly ----
0de442  mov [-r0],r9
0de444  mov [-r0],r8
0de446  mov [-r0],r6
0de448  extp 0x80, #0x1
0de44c  mov r4,0x2004
0de450  extp 0x80, #0x1
0de454  mov r5,0x2006
0de458  sub r4,#0xffff
0de45c  subc r5,#0xffff
0de460  jmpa cc_EQ,0x0de4e0
0de464  extp 0x80, #0x1
0de468  mov r8,0x2004
0de46c  extp 0x80, #0x1
0de470  mov r9,0x2006
0de474  extp 0x80, #0x1
0de478  mov r14,0x2014
0de47c  jmpa cc_UC,0x0de4b2
0de480  LAB_0de480: exts r9, #0x1
0de482  movb RL4,[r8]
0de484  movbz r12,RL4
0de486  mov r13,#0x0
0de488  LAB_0de488: mov r4,r14
0de48a  xor r4,r12
0de48c  and r4,#0x1
0de48e  cmp r4,#0x0
0de490  jmpr cc_EQ,0x0de49e
0de492  mov r4,r14
0de494  shr r4,#0x1
0de496  xor r4,#0xa001
0de49a  mov r14,r4
0de49c  jmpr cc_UC,0x0de4a0
0de49e  LAB_0de49e: shr r14,#0x1
0de4a0  LAB_0de4a0: ashr r12,#0x1
0de4a2  add r13,#0x1
0de4a4  cmp r13,#0x8
0de4a8  jmpr cc_C,0x0de488
0de4aa  add r8,#0x1
0de4ac  addc r9,#0x0
0de4ae  srvwdt
0de4b2  LAB_0de4b2: extp 0x80, #0x1
0de4b6  mov r4,0x2008
0de4ba  extp 0x80, #0x1
0de4be  mov r5,0x200a
0de4c2  mov r10,r8
0de4c4  mov r11,r9
0de4c6  sub r10,r4
0de4c8  subc r11,r5
0de4ca  jmpa cc_ULE,0x0de480
0de4ce  extp 0x80, #0x1
0de4d2  cmp r14,0x2000
0de4d6  jmpr cc_NE,0x0de4dc
0de4d8  movb RL6,#0x0
0de4da  jmpr cc_UC,0x0de4e2
0de4dc  LAB_0de4dc: movb RL6,#0x1
0de4de  jmpr cc_UC,0x0de4e2
0de4e0  LAB_0de4e0: movb RL6,#0x1
0de4e2  LAB_0de4e2: movb RL4,RL6
0de4e4  mov r6,[r0+]
0de4e6  mov r8,[r0+]
0de4e8  mov r9,[r0+]
0de4ea  rets
*/
