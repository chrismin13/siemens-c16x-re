// obd_fault_test_status_upd @ 0c8c7a  (296 bytes)

/* updates OBD readiness/test-complete bits (0xE24E, 0xE1D0) and triggers similar-conditions
   envelope/trip confirmation (0c9642/0c9860/0c978c) for fault ids 0x26..0x29, 0x74, 0x75 */

void obd_fault_test_status_upd(ushort param_1,byte param_2)

{
  ushort uVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  
  uVar1 = (param_1 & 0xff) * 2 + 0xe24e;
  if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x20) != 0) {
    if ((*(byte *)((uint3)(*(short *)((uint3)((param_1 & 0xff) << 3) + 0x90e90) + 0xf +
                           (ushort)param_2 & 0x3fff) + 0x70000) & 8) == 0) {
      uVar3 = obd_fault_symptom_flags(param_1 & 0xff);
      if ((uVar3 & 8) == 0) {
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x10;
        uVar1 = ((param_1 & 0xff) >> 4) * 2 + 0xe1d0;
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & ~(1 << (param_1 & 0xf));
      }
    }
    else {
      bVar2 = obd_simcond_slot(param_1 & 0xff);
      if (bVar2 < 6) {
        if (bVar2 < 4) {
          if (param_2 == 1) {
            sVar4 = (ushort)bVar2 * 6 + -0x1e06;
            uVar5 = 0xe348;
          }
          else {
            if (param_2 == 2) {
              sVar4 = (ushort)bVar2 * 6 + -0x1dee;
            }
            else {
              sVar4 = (ushort)bVar2 * 6 + -0x1dd6;
            }
            uVar5 = 0xe34c;
          }
        }
        else {
          sVar4 = (ushort)bVar2 * 6 + -0x1dd6;
          if (bVar2 == 4) {
            uVar5 = 0xe344;
          }
          else {
            uVar5 = 0xe340;
          }
        }
        obd_simcond_store_env(uVar5);
        if ((PSW & 0x40) != 0) {
          obd_flt_trip_confirm(sVar4 + 4,param_2,param_1 & 0xff);
        }
        obd_simcond_sync_state(bVar2);
      }
      else if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x10) == 0) {
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x10;
        obd_flt_trip_confirm(uVar1,param_2,param_1 & 0xff);
      }
    }
  }
  return;
}


/* ---- disassembly ----
0c8c7a  mov [-r0],r8
0c8c7c  mov [-r0],r7
0c8c7e  mov [-r0],r6
0c8c80  mov r7,r12
0c8c82  mov r1,r13
0c8c84  mov r8,#0xe24e
0c8c88  movbz r12,RL7
0c8c8a  shl r12,#0x1
0c8c8c  add r8,r12
0c8c8e  movb RL2,[r8]
0c8c90  jb r2.0x5,0x0c8c98
0c8c94  jmpa cc_UC,0x0c8d9a
0c8c98  LAB_0c8c98: movbz r12,RL7
0c8c9a  shl r12,#0x3
0c8c9c  mov r13,[r12+#0x8e90]
0c8ca0  add r13,#0xf
0c8ca4  movbz r12,RL1
0c8ca6  add r13,r12
0c8ca8  movb RL2,[r13]
0c8caa  jnb r2.0x3,0x0c8d5a
0c8cae  mov [-r0],r1
0c8cb0  movbz r12,RL7
0c8cb2  calls 0x0c8e24
0c8cb6  movb RL6,RL4
0c8cb8  mov r1,[r0+]
0c8cba  movbz r12,RL6
0c8cbc  cmp r12,#0x6
0c8cbe  jmpr cc_SLT,0x0c8cca
0c8cc0  movb RL6,[r8]
0c8cc2  jb r6.0x4,0x0c8d9a
0c8cc6  jmpa cc_UC,0x0c8d88
0c8cca  LAB_0c8cca: cmpb RL6,#0x4
0c8ccc  jmpr cc_NC,0x0c8d14
0c8cce  cmpb RL1,#0x1
0c8cd0  jmpr cc_NE,0x0c8ce8
0c8cd2  mov r12,#0xe1fa
0c8cd6  movbz r8,RL6
0c8cd8  mov r13,r8
0c8cda  shl r13,#0x2
0c8cdc  sub r13,r8
0c8cde  shl r13,#0x1
0c8ce0  add r12,r13
0c8ce2  mov r13,#0xe348
0c8ce6  jmpr cc_UC,0x0c8d34
0c8ce8  LAB_0c8ce8: cmpb RL1,#0x2
0c8cea  jmpr cc_NE,0x0c8cfe
0c8cec  mov r12,#0xe212
0c8cf0  movbz r8,RL6
0c8cf2  mov r13,r8
0c8cf4  shl r13,#0x2
0c8cf6  sub r13,r8
0c8cf8  shl r13,#0x1
0c8cfa  add r12,r13
0c8cfc  jmpr cc_UC,0x0c8d0e
0c8cfe  LAB_0c8cfe: mov r12,#0xe22a
0c8d02  movbz r8,RL6
0c8d04  mov r13,r8
0c8d06  shl r13,#0x2
0c8d08  sub r13,r8
0c8d0a  shl r13,#0x1
0c8d0c  add r12,r13
0c8d0e  LAB_0c8d0e: mov r13,#0xe34c
0c8d12  jmpr cc_UC,0x0c8d34
0c8d14  LAB_0c8d14: mov r12,#0xe22a
0c8d18  movbz r8,RL6
0c8d1a  mov r13,r8
0c8d1c  shl r13,#0x2
0c8d1e  sub r13,r8
0c8d20  shl r13,#0x1
0c8d22  add r12,r13
0c8d24  movbz r8,RL6
0c8d26  sub r8,#0x4
0c8d28  jmpr cc_EQ,0x0c8d30
0c8d2a  mov r13,#0xe340
0c8d2e  jmpr cc_UC,0x0c8d34
0c8d30  LAB_0c8d30: mov r13,#0xe344
0c8d34  LAB_0c8d34: mov r8,r1
0c8d36  mov [-r0],r12
0c8d38  calls 0x0c9642
0c8d3c  mov r12,[r0+]
0c8d3e  mov r1,r8
0c8d40  jnb 0xff10.0x6,0x0c8d52
0c8d44  mov r8,r1
0c8d46  add r12,#0x4
0c8d48  mov r1,r8
0c8d4a  movbz r13,RL1
0c8d4c  movbz r14,RL7
0c8d4e  calla cc_UC,0x0c9860
0c8d52  LAB_0c8d52: movbz r12,RL6
0c8d54  calla cc_UC,0x0c978c
0c8d58  jmpr cc_UC,0x0c8d9a
0c8d5a  LAB_0c8d5a: movbz r12,RL7
0c8d5c  calls 0x0b74aa
0c8d60  jb r4.0x3,0x0c8d9a
0c8d64  movb RL6,[r8]
0c8d66  bset r6.0x4
0c8d68  movb [r8],RL6
0c8d6a  mov r8,#0xe1d0
0c8d6e  movbz r6,RL7
0c8d70  shr r6,#0x4
0c8d72  shl r6,#0x1
0c8d74  add r8,r6
0c8d76  mov r6,[r8]
0c8d78  and r7,#0xf
0c8d7c  mov r12,#0x1
0c8d7e  shl r12,r7
0c8d80  cpl r12
0c8d82  and r6,r12
0c8d84  mov [r8],r6
0c8d86  jmpr cc_UC,0x0c8d9a
0c8d88  LAB_0c8d88: movb RL6,[r8]
0c8d8a  bset r6.0x4
0c8d8c  movb [r8],RL6
0c8d8e  mov r12,r8
0c8d90  mov r6,r1
0c8d92  movbz r13,RL1
0c8d94  movbz r14,RL7
0c8d96  calla cc_UC,0x0c9860
0c8d9a  LAB_0c8d9a: mov r6,[r0+]
0c8d9c  mov r7,[r0+]
0c8d9e  mov r8,[r0+]
0c8da0  rets
*/
