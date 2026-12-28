// can2_il_request @ 09b774  (192 bytes)

/* CAN2 middle layer: 0x1D start (message layer on, controller on), 0x1E stop, 0x1F set the
   controller up again after bus-off, 0x20 bus status; from below 0x11 bus status and 0x0E first
   frame seen, both passed to the network manager can2_nm_sm. Wrong codes count 0xCC5F (09b774) */

void can2_il_request(ushort param_1)

{
  char cVar1;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
  if (cVar1 == '\x11') {
    DAT_00fc20 = *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  }
  else {
    if (cVar1 != '\x0e') {
      if (cVar1 == '\x1d') {
        DAT_00fc1c = 0x17;
        can2_drv_api(0xfc1c);
        DAT_00fc18 = 0x1a;
      }
      else if (cVar1 == '\x1e') {
        DAT_00fc1c = 0x18;
        can2_drv_api(0xfc1c);
        DAT_00fc18 = 0x1b;
      }
      else {
        if (cVar1 != '\x1f') {
          if (cVar1 == ' ') {
            DAT_00fc18 = 0x1c;
            can2_hw_request(0xfc18);
            *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = DAT_00fc1a;
            return;
          }
          DAT_00cc5f = DAT_00cc5f + '\x01';
          return;
        }
        DAT_00fc18 = 0x19;
      }
      can2_hw_request(0xfc18);
      return;
    }
    DAT_00fc20 = 0x50;
  }
  DAT_00fc1e = 0x16;
  can2_nm_sm(0xfc1e);
  return;
}


/* ---- disassembly ----
09b774  movb RL1,[r12]
09b776  cmpb RL1,#0x11
09b77a  jmpr cc_EQ,0x09b79e
09b77c  cmpb RL1,#0xe
09b780  jmpr cc_EQ,0x09b7b0
09b782  cmpb RL1,#0x1d
09b786  jmpr cc_EQ,0x09b7ca
09b788  cmpb RL1,#0x1e
09b78c  jmpr cc_EQ,0x09b7e4
09b78e  cmpb RL1,#0x1f
09b792  jmpr cc_EQ,0x09b7fe
09b794  cmpb RL1,#0x20
09b798  jmpr cc_EQ,0x09b810
09b79a  jmpa cc_UC,0x09b82e
09b79e  LAB_09b79e: movb RL1,#0x16
09b7a2  movb 0xfc1e,RL1
09b7a6  movb RL2,[r12+#0x2]
09b7aa  movb 0xfc20,RL2
09b7ae  jmpr cc_UC,0x09b7c0
09b7b0  LAB_09b7b0: movb RL1,#0x16
09b7b4  movb 0xfc1e,RL1
09b7b8  movb RL2,#0x50
09b7bc  movb 0xfc20,RL2
09b7c0  LAB_09b7c0: mov r12,#0xfc1e
09b7c4  calls 0x09bfb6
09b7c8  rets
09b7ca  LAB_09b7ca: movb RL1,#0x17
09b7ce  movb 0xfc1c,RL1
09b7d2  mov r12,#0xfc1c
09b7d6  calls 0x09b834
09b7da  movb RL1,#0x1a
09b7de  movb 0xfc18,RL1
09b7e2  jmpr cc_UC,0x09b806
09b7e4  LAB_09b7e4: movb RL1,#0x18
09b7e8  movb 0xfc1c,RL1
09b7ec  mov r12,#0xfc1c
09b7f0  calls 0x09b834
09b7f4  movb RL1,#0x1b
09b7f8  movb 0xfc18,RL1
09b7fc  jmpr cc_UC,0x09b806
09b7fe  LAB_09b7fe: movb RL1,#0x19
09b802  movb 0xfc18,RL1
09b806  LAB_09b806: mov r12,#0xfc18
09b80a  calls 0x09ba44
09b80e  rets
09b810  LAB_09b810: movb RL1,#0x1c
09b814  caseD_51: movb 0xfc18,RL1
09b818  mov [-r0],r12
09b81a  mov r12,#0xfc18
09b81e  calls 0x09ba44
09b822  mov r12,[r0+]
09b824  movb RL1,0xfc1a
09b828  movb [r12+#0x2],RL1
09b82c  rets
09b82e  LAB_09b82e: subb 0xcc5f,0xff1e
09b832  rets
*/
