// obd_mil_status_summary @ 0b77d6  (122 bytes)

/* Looks through the 10 slots and returns: bit 2 = a fault keeps the lamp on (0xE24E bit 3), bit 0 =
   an active fault asks for the lamp (0b7720), bit 1 = the same with symptom flag 4. Used by PID 01
   (0cdb72) and the lamp control (0d54ec) */

byte obd_mil_status_summary(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  byte bVar5;
  
  bVar3 = 0;
  bVar5 = 0;
  if (v_flt_count != 0) {
    do {
      bVar1 = (&v_flt_tab)[(uint3)bVar5 * 0x20];
      if (((&v_flt_id_state)[(uint3)bVar1 * 2] & 8) == 0) {
        bVar2 = 0;
      }
      else {
        bVar2 = 4;
      }
      bVar2 = bVar3 | bVar2;
      bVar3 = bVar2;
      if (((((&DAT_00d1fe)[(uint3)bVar5 * 0x20] & 2) != 0) &&
          (cVar4 = obd_fault_mil_cond(bVar5), cVar4 != '\0')) &&
         (bVar3 = bVar2 | 1,
         (*(byte *)((uint3)(*(short *)((uint3)bVar1 * 8 + 0x90e90) + 0xf +
                            (ushort)*(byte *)(&DAT_00d1fc + (uint3)bVar5 * 0x10) & 0x3fff) + 0x70000
                   ) & 4) != 0)) {
        bVar3 = bVar2 | 3;
      }
      bVar5 = bVar5 + 1;
    } while (bVar5 < v_flt_count);
  }
  return bVar3;
}


/* ---- disassembly ----
0b77d6  mov [-r0],r8
0b77d8  mov [-r0],r7
0b77da  mov [-r0],r6
0b77dc  movb RL1,#0x0
0b77de  movb RL6,#0x0
0b77e0  movb RL2,#0x0
0b77e2  cmpb RL2,0xc81a
0b77e6  jmpr cc_NC,0x0b7846
0b77e8  LAB_0b77e8: movbz r8,RL6
0b77ea  shl r8,#0x5
0b77ec  movb RL7,[r8+#0xd1fa]
0b77f0  mov r12,r1
0b77f2  movbz r13,RL7
0b77f4  shl r13,#0x1
0b77f6  movb RL1,[r13+#0xe24e]
0b77fa  jnb r1.0x3,0x0b7802
0b77fe  movb RL1,#0x4
0b7800  jmpr cc_UC,0x0b7804
0b7802  LAB_0b7802: movb RL1,#0x0
0b7804  LAB_0b7804: mov r2,r12
0b7806  orb RL2,RL1
0b7808  movb RL1,RL2
0b780a  movb RL2,[r8+#0xd1fe]
0b780e  jnb r2.0x1,0x0b783e
0b7812  mov [-r0],r1
0b7814  movbz r12,RL6
0b7816  calls 0x0b7720
0b781a  mov r1,[r0+]
0b781c  cmpb RL4,#0x0
0b781e  jmpr cc_EQ,0x0b783e
0b7820  bset r1.0x0
0b7822  movb RL2,[r8+#0xd1fc]
0b7826  movbz r8,RL2
0b7828  movbz r7,RL7
0b782a  shl r7,#0x3
0b782c  mov r12,[r7+#0x8e90]
0b7830  add r12,#0xf
0b7834  add r12,r8
0b7836  movb RL7,[r12]
0b7838  jnb r7.0x2,0x0b783e
0b783c  bset r1.0x1
0b783e  LAB_0b783e: addb RL6,#0x1
0b7840  cmpb RL6,0xc81a
0b7844  jmpr cc_C,0x0b77e8
0b7846  LAB_0b7846: movb RL4,RL1
0b7848  mov r6,[r0+]
0b784a  mov r7,[r0+]
0b784c  mov r8,[r0+]
0b784e  rets
*/
