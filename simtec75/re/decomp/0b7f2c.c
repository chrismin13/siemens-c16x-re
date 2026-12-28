// diag_boot_id_init @ 0b7f2c  (108 bytes)

/* At start-up copies a 5-character ID of the boot program (boot 0x03FC0) to 0xC89C, or the default
   'C 2.1' (0x91488) when that is blank. Called from 0dccaa */

void diag_boot_id_init(void)

{
  char cVar1;
  bool bVar2;
  ushort uVar3;
  byte bVar4;
  ushort uVar5;
  undefined1 *puVar6;
  ushort uVar7;
  undefined1 auStack_6 [6];
  
  bVar4 = 0;
  cVar1 = DAT_003fc0;
  while ((cVar1 == -1 && (bVar4 = bVar4 + 1, bVar4 < 5))) {
    cVar1 = *(char *)(uint3)(bVar4 + 0x3fc0 & 0x3fff);
  }
  if (bVar4 == 5) {
    uVar5 = 0x9488;
    puVar6 = auStack_6;
    uVar7 = 5;
    do {
      uVar3 = uVar5 & 0x3fff;
      uVar5 = uVar5 + 1;
      *(undefined1 *)((uint3)((ushort)puVar6 & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)uVar3 + 0x70000);
      puVar6 = puVar6 + 1;
      bVar2 = 1 < uVar7;
      uVar7 = uVar7 - 1;
    } while (bVar2);
    bVar4 = 0;
    do {
      (&v_boot_id)[(ushort)bVar4] =
           *(undefined1 *)((uint3)((ushort)(auStack_6 + bVar4) & 0x3fff) + 0x70000);
      bVar4 = bVar4 + 1;
    } while (bVar4 < 5);
  }
  else {
    bVar4 = 0;
    do {
      (&v_boot_id)[(ushort)bVar4] = *(undefined1 *)(uint3)(bVar4 + 0x3fc0 & 0x3fff);
      bVar4 = bVar4 + 1;
    } while (bVar4 < 5);
  }
  return;
}


/* ---- disassembly ----
0b7f2c  sub r0,#0x6
0b7f2e  movb RL1,#0x0
0b7f30  extp 0x0, #0x1
0b7f34  movb RL2,0x3fc0
0b7f38  cmpb RL2,#0xff
0b7f3c  jmpr cc_NE,0x0b7f54
0b7f3e  LAB_0b7f3e: addb RL1,#0x1
0b7f40  cmpb RL1,#0x5
0b7f42  jmpr cc_NC,0x0b7f54
0b7f44  movbz r12,RL1
0b7f46  extp 0x0, #0x1
0b7f4a  movb RL2,[r12+#0x3fc0]
0b7f4e  cmpb RL2,#0xff
0b7f52  jmpr cc_EQ,0x0b7f3e
0b7f54  LAB_0b7f54: cmpb RL1,#0x5
0b7f56  jmpr cc_NE,0x0b7f7e
0b7f58  mov r12,#0x9488
0b7f5c  mov r13,r0
0b7f5e  mov r14,#0x5
0b7f60  LAB_0b7f60: movb [r13],[r12+]
0b7f62  add r13,#0x1
0b7f64  cmpd1 r14,#0x1
0b7f66  jmpr cc_UGT,0x0b7f60
0b7f68  movb RL1,#0x0
0b7f6a  LAB_0b7f6a: movbz r12,RL1
0b7f6c  mov r13,r12
0b7f6e  add r13,r0
0b7f70  movb RL2,[r13]
0b7f72  movb [r12+#0xc89c],RL2
0b7f76  addb RL1,#0x1
0b7f78  cmpb RL1,#0x5
0b7f7a  jmpr cc_C,0x0b7f6a
0b7f7c  jmpr cc_UC,0x0b7f94
0b7f7e  LAB_0b7f7e: movb RL1,#0x0
0b7f80  LAB_0b7f80: movbz r12,RL1
0b7f82  extp 0x0, #0x1
0b7f86  movb RL2,[r12+#0x3fc0]
0b7f8a  movb [r12+#0xc89c],RL2
0b7f8e  addb RL1,#0x1
0b7f90  cmpb RL1,#0x5
0b7f92  jmpr cc_C,0x0b7f80
0b7f94  LAB_0b7f94: add r0,#0x6
0b7f96  rets
*/
