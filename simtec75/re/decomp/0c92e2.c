// obd_misf_cat_mon_done @ 0c92e2  (32 bytes)

/* called by 0c6b3a after 200-rev window: sets test-ran bit 0x20 on 4 cat-damage similar-cond
   records 0xE1FA[0..3]+4 */

void obd_misf_cat_mon_done(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    uVar1 = (ushort)bVar2 * 6 + 0xe1fe;
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x20;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 4);
  return;
}


/* ---- disassembly ----
0c92e2  movb RL1,#0x0
0c92e4  LAB_0c92e4: mov r12,#0xe1fe
0c92e8  movbz r13,RL1
0c92ea  mov r14,r13
0c92ec  shl r14,#0x2
0c92ee  sub r14,r13
0c92f0  shl r14,#0x1
0c92f2  add r12,r14
0c92f4  movb RL2,[r12]
0c92f6  bset r2.0x5
0c92f8  movb [r12],RL2
0c92fa  addb RL1,#0x1
0c92fc  cmpb RL1,#0x4
0c92fe  jmpr cc_C,0x0c92e4
0c9300  rets
*/
