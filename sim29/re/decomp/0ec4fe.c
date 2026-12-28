// FUN_0ec4fe @ 0ec4fe  (96 bytes)

void FUN_0ec4fe(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = PSW;
  PSW = uVar2 & 0xfff | 0x7000;
  bVar1 = DAT_00fdd2;
  if ((bVar1 & 1) == 0) {
                    /* WARNING: Could not emulate address calculation at 0x0ec516 */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)(uint3)(DAT_00f557 + 0x4b8e) | 0xe0000))();
    return;
  }
  bVar1 = DAT_00fdd2;
  if ((bVar1 & 2) == 0) {
                    /* WARNING: Could not emulate address calculation at 0x0ec67e */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)(uint3)(DAT_00f558 + 0x4ba8) | 0xe0000))();
    return;
  }
  bVar1 = DAT_00fdd2;
  if ((bVar1 & 4) == 0) {
                    /* WARNING: Could not emulate address calculation at 0x0ec7e4 */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)(uint3)(DAT_00f559 + 0x4bc2) | 0xe0000))();
    return;
  }
  bVar1 = DAT_00fdd2;
  if ((bVar1 & 8) != 0) {
    return;
  }
                    /* WARNING: Could not emulate address calculation at 0x0ec94a */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)(uint3)(DAT_00f55a + 0x4bdc) | 0xe0000))();
  return;
}


/* ---- disassembly ----
0ec4fe  scxt 0xfe10,#0xfbea
0ec502  bfldh 0xff10,#0xf0,#0x70
0ec506  nop
0ec508  movb RL0,0xfdd2
0ec50c  andb RL0,#0x1
0ec50e  jmpa cc_NE,0x0ec670
0ec512  movbz r2,0xf557
0ec516  mov r2,[r2+#0x4b8e]
0ec51a  jmpi cc_UC,[r2]
0ec670  LAB_0ec670: movb RL0,0xfdd2
0ec674  andb RL0,#0x2
0ec676  jmpa cc_NE,0x0ec7d6
0ec67a  movbz r2,0xf558
0ec67e  mov r2,[r2+#0x4ba8]
0ec682  jmpi cc_UC,[r2]
0ec7d6  LAB_0ec7d6: movb RL0,0xfdd2
0ec7da  andb RL0,#0x4
0ec7dc  jmpa cc_NE,0x0ec93a
0ec7e0  movbz r2,0xf559
0ec7e4  mov r2,[r2+#0x4bc2]
0ec7e8  jmpi cc_UC,[r2]
0ec93a  LAB_0ec93a: movb RL0,0xfdd2
0ec93e  andb RL0,#0x8
0ec942  jmpa cc_NE,0x0ecaa4
0ec946  movbz r2,0xf55a
0ec94a  mov r2,[r2+#0x4bdc]
0ec94e  jmpi cc_UC,[r2]
0ecaa4  LAB_0ecaa4: pop 0xfe10
0ecaa6  reti
*/
