// io_dig_inputs_sample @ 0e68ea  (148 bytes)

/* 10 ms digital switch input debouncer (called from sys_main & task 0x0D): double-reads
   P2.10->0xFDC6.10, P3.1->0xFDC8.1, ~P8.4->0xFDCA.4 separated by 15 T1 ticks (40 us) (S75 096252)
    */

void io_dig_inputs_sample(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  short sVar7;
  short sVar8;
  ushort uVar9;
  
  uVar2 = P2;
  uVar1 = Ram00fdc6;
  uVar1 = (uVar2 ^ uVar1) & 0x400;
  uVar3 = P3;
  uVar2 = Ram00fdc8;
  uVar2 = (uVar3 ^ uVar2) & 2;
  bVar6 = DAT_00fdca;
  uVar3 = P8;
  uVar3 = (bVar6 ^ uVar3 ^ 0x10) & 0x10;
  sVar7 = T1;
  do {
    sVar8 = T1;
  } while ((ushort)(sVar8 - sVar7) < 0xf);
  if (uVar1 != 0) {
    uVar9 = P2;
    uVar4 = Ram00fdc6;
    uVar5 = Ram00fdc6;
    Ram00fdc6 = (uVar9 ^ uVar4) & uVar1 ^ uVar5;
  }
  if (uVar2 != 0) {
    uVar5 = P3;
    uVar1 = Ram00fdc8;
    uVar4 = Ram00fdc8;
    Ram00fdc8 = (uVar5 ^ uVar1) & uVar2 ^ uVar4;
  }
  if ((char)uVar3 != '\0') {
    bVar6 = DAT_00fdca;
    uVar2 = P8;
    uVar1 = Ram00fdca;
    Ram00fdca = (bVar6 ^ uVar2 ^ 0x10) & uVar3 ^ uVar1;
  }
  return;
}


/* ---- disassembly ----
0e68ea  mov [-r0],r6
0e68ec  mov r12,0xffc0
0e68f0  xor r12,0xfdc6
0e68f4  and r12,#0x400
0e68f8  mov r13,0xffc4
0e68fc  xor r13,0xfdc8
0e6900  and r13,#0x2
0e6902  movb RL4,0xfdca
0e6906  movbz r4,RL4
0e6908  xor r4,0xffd4
0e690c  xor r4,#0x10
0e6910  and r4,#0x10
0e6914  movb RL6,RL4
0e6916  mov r14,0xfe52
0e691a  LAB_0e691a: mov r4,0xfe52
0e691e  sub r4,r14
0e6920  cmp r4,#0xf
0e6924  jmpr cc_C,0x0e691a
0e6926  cmp r12,#0x0
0e6928  jmpr cc_EQ,0x0e6940
0e692a  mov r4,0xffc0
0e692e  xor r4,0xfdc6
0e6932  and r4,r12
0e6934  and r4,#0x400
0e6938  xor r4,0xfdc6
0e693c  mov 0xfdc6,r4
0e6940  LAB_0e6940: cmp r13,#0x0
0e6942  jmpr cc_EQ,0x0e6958
0e6944  mov r4,0xffc4
0e6948  xor r4,0xfdc8
0e694c  and r4,r13
0e694e  and r4,#0x2
0e6950  xor r4,0xfdc8
0e6954  mov 0xfdc8,r4
0e6958  LAB_0e6958: cmpb RL6,#0x0
0e695a  jmpr cc_EQ,0x0e697a
0e695c  movb RL4,0xfdca
0e6960  movbz r4,RL4
0e6962  xor r4,0xffd4
0e6966  xor r4,#0x10
0e696a  movbz r5,RL6
0e696c  and r4,r5
0e696e  and r4,#0x10
0e6972  xor r4,0xfdca
0e6976  mov 0xfdca,r4
0e697a  LAB_0e697a: mov r6,[r0+]
0e697c  rets
*/
