// obd_simcond_heal_step @ 0c9706  (108 bytes)

/* end-of-cycle healing step for 6-byte similar-cond record R12: if similar conditions met (0c9560),
   decrements 3-good-trip MIL-off counter; else decrements 80-cycle clear counter -> 0c9772 */

void obd_simcond_heal_step(short param_1)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  
  uVar1 = param_1 + 4;
  bVar5 = *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000);
  if ((bVar5 & 8) == 0) {
    obd_simcond_match();
    if ((PSW & 0x40) == 0) {
      if (((bVar5 & 4) != 0) ||
         (cVar3 = *(char *)((uint3)(param_1 + 5U & 0x3fff) + 0x70000) + -1,
         *(char *)((uint3)(param_1 + 5U & 0x3fff) + 0x70000) = cVar3, cVar3 != '\0'))
      goto LAB_0c976a;
      bVar4 = 0;
    }
    else {
      bVar4 = bVar5 & 0xfc;
      bVar2 = bVar5 & 4;
      bVar5 = bVar4;
      if (bVar2 != 0) goto LAB_0c976a;
      *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x3f;
    }
    obd_simcond_clear_rec();
    bVar5 = bVar4;
  }
  else {
    obd_simcond_match();
    if (((PSW & 0x40) != 0) &&
       (bVar2 = (bVar5 & 3) - 1, bVar5 = bVar5 & 0xfc | bVar2, (bVar2 & 3) == 0)) {
      bVar5 = bVar5 & 0xf7;
    }
  }
LAB_0c976a:
  *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) = bVar5;
  return;
}


/* ---- disassembly ----
0c9706  mov [-r0],r8
0c9708  mov [-r0],r6
0c970a  mov r8,r12
0c970c  add r8,#0x4
0c970e  movb RL6,[r8]
0c9710  jnb r6.0x3,0x0c9734
0c9714  calls 0x0c9560
0c9718  jnb 0xff10.0x6,0x0c976a
0c971c  movb RL1,RL6
0c971e  andb RL1,#0xfc
0c9722  andb RL6,#0x3
0c9724  subb RL6,#0x1
0c9726  orb RL1,RL6
0c9728  movb RL6,RL1
0c972a  movb RL1,RL6
0c972c  andb RL1,#0x3
0c972e  jmpr cc_NE,0x0c976a
0c9730  bclr r6.0x3
0c9732  jmpr cc_UC,0x0c976a
0c9734  LAB_0c9734: mov [-r0],r12
0c9736  calls 0x0c9560
0c973a  mov r12,[r0+]
0c973c  jnb 0xff10.0x6,0x0c9752
0c9740  andb RL6,#0xfc
0c9744  jb r6.0x2,0x0c976a
0c9748  movb RL1,[r8]
0c974a  andb RL1,#0x3f
0c974e  movb [r8],RL1
0c9750  jmpr cc_UC,0x0c9766
0c9752  LAB_0c9752: jb r6.0x2,0x0c976a
0c9756  mov r13,r12
0c9758  add r13,#0x5
0c975a  movb RL1,[r13]
0c975c  subb RL1,#0x1
0c975e  movb [r13],RL1
0c9760  cmpb RL1,#0x0
0c9762  jmpr cc_NE,0x0c976a
0c9764  movb RL6,#0x0
0c9766  LAB_0c9766: calla cc_UC,0x0c9772
0c976a  LAB_0c976a: movb [r8],RL6
0c976c  mov r6,[r0+]
0c976e  mov r8,[r0+]
0c9770  ret
*/
