// obd_drivecycle_end_heal @ 0c904c  (404 bytes)

/* engine-stop init (0d97a8): runs end-of-drive-cycle healing across stored faults; calls 0c9706
   (similar-cond) for table 0x91FA2 ids and decrements 3-trip MIL-off counter for other OBD faults
    */

void obd_drivecycle_end_heal(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  short sVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  ushort uVar8;
  
  bVar6 = 0;
  if (v_flt_count != 0) {
    do {
      bVar5 = (&v_flt_tab)[(uint3)bVar6 * 0x20];
      uVar8 = obd_fault_symptom_flags(bVar5);
      if ((uVar8 & 8) != 0) {
        bVar7 = obd_simcond_slot(bVar5);
        if (bVar7 < 6) {
          if (bVar7 < 4) {
            sVar4 = (ushort)bVar7 * 6;
            uVar8 = sVar4 + 0xe1fe;
            if (((*(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 0x20) != 0) &&
               ((*(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 0x10) == 0)) {
              obd_simcond_heal_step(sVar4 + -0x1e06);
            }
            uVar1 = sVar4 + 0xe216;
            if (((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x20) != 0) &&
               ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x10) == 0)) {
              obd_simcond_heal_step(sVar4 + -0x1dee);
            }
            uVar2 = sVar4 + 0xe22e;
            if (((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) & 0x20) != 0) &&
               ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) & 0x10) == 0)) {
              obd_simcond_heal_step(sVar4 + -0x1dd6);
            }
            obd_simcond_sync_state(bVar7);
            *(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) =
                 *(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 0xcf;
            *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
                 *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xcf;
            *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
                 *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) & 0xcf;
          }
          else {
            sVar4 = (ushort)(byte)(bVar7 - 4) * 6;
            uVar8 = sVar4 + 0xe246;
            if (((*(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 0x20) != 0) &&
               ((*(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 0x10) == 0)) {
              obd_simcond_heal_step(sVar4 + -0x1dbe);
            }
            obd_simcond_sync_state(bVar7);
            *(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) =
                 *(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) & 0xcf;
          }
        }
        else {
          uVar8 = (ushort)bVar5 * 2 + 0xe24e;
          bVar7 = *(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000);
          if ((((bVar7 & 0x20) != 0) && ((bVar7 & 0x10) == 0)) &&
             ((bVar5 != 0x48 || (((v_crc_status & 0x100) != 0 && ((v_crc_status & 8) != 0)))))) {
            if ((bVar7 & 8) == 0) {
              bVar5 = bVar7 & 0xfc;
              if ((bVar7 & 4) == 0) {
                bVar5 = bVar7 & 0x7c;
              }
            }
            else {
              bVar3 = (bVar7 & 3) - 1;
              bVar5 = bVar7 & 0xfc | bVar3;
              if ((bVar3 & 3) == 0) {
                bVar5 = bVar5 & 0xf7;
              }
            }
            *(byte *)((uint3)(uVar8 & 0x3fff) + 0x70000) = bVar5;
          }
        }
      }
      bVar6 = bVar6 + 1;
    } while (bVar6 < v_flt_count);
  }
  return;
}


/* ---- disassembly ----
0c904c  mov [-r0],r9
0c904e  mov [-r0],r8
0c9050  mov [-r0],r7
0c9052  mov [-r0],r6
0c9054  movb RL2,#0x0
0c9056  movb RL1,#0x0
0c9058  cmpb RL1,0xc81a
0c905c  jmpa cc_NC,0x0c91d6
0c9060  LAB_0c9060: movbz r8,RL2
0c9062  shl r8,#0x5
0c9064  movb RL7,[r8+#0xd1fa]
0c9068  mov r8,r2
0c906a  movbz r12,RL7
0c906c  calls 0x0b74aa
0c9070  mov r2,r8
0c9072  jb r4.0x3,0x0c907a
0c9076  jmpa cc_UC,0x0c91cc
0c907a  LAB_0c907a: mov r8,r2
0c907c  movbz r12,RL7
0c907e  calls 0x0c8e24
0c9082  movb RL6,RL4
0c9084  mov r2,r8
0c9086  movbz r8,RL6
0c9088  cmp r8,#0x6
0c908a  jmpr cc_SLT,0x0c90ee
0c908c  mov r12,#0xe24e
0c9090  movbz r8,RL7
0c9092  shl r8,#0x1
0c9094  add r12,r8
0c9096  movb RL1,[r12]
0c9098  jb r1.0x5,0x0c90a0
0c909c  jmpa cc_UC,0x0c91cc
0c90a0  LAB_0c90a0: jnb r1.0x4,0x0c90a8
0c90a4  jmpa cc_UC,0x0c91cc
0c90a8  LAB_0c90a8: cmpb RL7,#0x48
0c90ac  jmpr cc_NE,0x0c90c2
0c90ae  mov r8,0xf3b0
0c90b2  jb r8.0x8,0x0c90ba
0c90b6  jmpa cc_UC,0x0c91cc
0c90ba  LAB_0c90ba: jb r8.0x3,0x0c90c2
0c90be  jmpa cc_UC,0x0c91cc
0c90c2  LAB_0c90c2: jnb r1.0x3,0x0c90de
0c90c6  movb RL6,RL1
0c90c8  andb RL6,#0xfc
0c90cc  andb RL1,#0x3
0c90ce  subb RL1,#0x1
0c90d0  orb RL6,RL1
0c90d2  movb RL1,RL6
0c90d4  movb RL6,RL1
0c90d6  andb RL6,#0x3
0c90d8  jmpr cc_NE,0x0c90e8
0c90da  bclr r1.0x3
0c90dc  jmpr cc_UC,0x0c90e8
0c90de  LAB_0c90de: andb RL1,#0xfc
0c90e2  jb r1.0x2,0x0c90e8
0c90e6  bclr r1.0x7
0c90e8  LAB_0c90e8: movb [r12],RL1
0c90ea  jmpa cc_UC,0x0c91cc
0c90ee  LAB_0c90ee: cmpb RL6,#0x4
0c90f0  jmpa cc_NC,0x0c918a
0c90f4  mov r7,#0xe1fe
0c90f8  movbz r8,RL6
0c90fa  mov r9,r8
0c90fc  shl r8,#0x2
0c90fe  sub r8,r9
0c9100  shl r8,#0x1
0c9102  add r7,r8
0c9104  movb RL1,[r7]
0c9106  jnb r1.0x5,0x0c911e
0c910a  movb RL1,[r7]
0c910c  jb r1.0x4,0x0c911e
0c9110  mov r9,r2
0c9112  mov r12,#0xe1fa
0c9116  add r12,r8
0c9118  calla cc_UC,0x0c9706
0c911c  mov r2,r9
0c911e  LAB_0c911e: mov r9,#0xe216
0c9122  add r9,r8
0c9124  movb RL1,[r9]
0c9126  jnb r1.0x5,0x0c913e
0c912a  movb RL1,[r9]
0c912c  jb r1.0x4,0x0c913e
0c9130  mov [-r0],r2
0c9132  mov r12,#0xe212
0c9136  add r12,r8
0c9138  calla cc_UC,0x0c9706
0c913c  mov r2,[r0+]
0c913e  LAB_0c913e: mov r12,#0xe22e
0c9142  add r12,r8
0c9144  movb RL1,[r12]
0c9146  jnb r1.0x5,0x0c9162
0c914a  movb RL1,[r12]
0c914c  jb r1.0x4,0x0c9162
0c9150  mov [-r0],r2
0c9152  mov [-r0],r12
0c9154  mov r12,#0xe22a
0c9158  add r12,r8
0c915a  calla cc_UC,0x0c9706
0c915e  mov r12,[r0+]
0c9160  mov r2,[r0+]
0c9162  LAB_0c9162: mov r8,r2
0c9164  mov [-r0],r12
0c9166  movbz r12,RL6
0c9168  calla cc_UC,0x0c978c
0c916c  mov r12,[r0+]
0c916e  mov r2,r8
0c9170  movb RL6,[r7]
0c9172  andb RL6,#0xcf
0c9176  movb [r7],RL6
0c9178  movb RL6,[r9]
0c917a  andb RL6,#0xcf
0c917e  movb [r9],RL6
0c9180  movb RL6,[r12]
0c9182  andb RL6,#0xcf
0c9186  movb [r12],RL6
0c9188  jmpr cc_UC,0x0c91cc
0c918a  LAB_0c918a: subb RL6,#0x4
0c918c  mov r8,#0xe246
0c9190  movbz r9,RL6
0c9192  mov r12,r9
0c9194  shl r12,#0x2
0c9196  sub r12,r9
0c9198  shl r12,#0x1
0c919a  add r8,r12
0c919c  movb RL7,[r8]
0c919e  jnb r7.0x5,0x0c91b8
0c91a2  movb RL7,[r8]
0c91a4  jb r7.0x4,0x0c91b8
0c91a8  mov r9,r2
0c91aa  mov r7,r12
0c91ac  mov r12,#0xe242
0c91b0  add r12,r7
0c91b2  calla cc_UC,0x0c9706
0c91b6  mov r2,r9
0c91b8  LAB_0c91b8: mov r9,r2
0c91ba  addb RL6,#0x4
0c91bc  movbz r12,RL6
0c91be  calla cc_UC,0x0c978c
0c91c2  mov r2,r9
0c91c4  movb RL6,[r8]
0c91c6  andb RL6,#0xcf
0c91ca  movb [r8],RL6
0c91cc  LAB_0c91cc: addb RL2,#0x1
0c91ce  cmpb RL2,0xc81a
0c91d2  jmpa cc_C,0x0c9060
0c91d6  LAB_0c91d6: mov r6,[r0+]
0c91d8  mov r7,[r0+]
0c91da  mov r8,[r0+]
0c91dc  mov r9,[r0+]
0c91de  rets
*/
