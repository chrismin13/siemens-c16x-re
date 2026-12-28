// obd_m09_cvn @ 0d75c8  (82 bytes)

/* OBD service 09, item 06 (pointer 90ba6): two check numbers, each 4 bytes with two leading zeros:
   program (90010, 90011) and calibration (73ee0, 73ee1). Stored values are sent, nothing is
   calculated. A changed calibration with a corrected checksum therefore shows another number. Reply
   length 11 */

void obd_m09_cvn(ushort param_1)

{
  *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = 6;
  *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0x70000) = 2;
  *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000) = uRam090011;
  *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0x70000) = uRam090010;
  *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000) = DAT_073ee1;
  *(undefined1 *)((uint3)(param_1 + 9 & 0x3fff) + 0x70000) = c_cal_crc_record;
  v_diag_len = 0xb;
  return;
}


/* ---- disassembly ----
0d75c8  movb RL1,#0x6
0d75ca  mov r13,r12
0d75cc  add r12,#0x1
0d75ce  movb [r13],RL1
0d75d0  movb RL2,#0x2
0d75d2  mov r13,r12
0d75d4  add r12,#0x1
0d75d6  movb [r13],RL2
0d75d8  movb RL3,#0x0
0d75da  mov r13,r12
0d75dc  add r12,#0x1
0d75de  movb [r13],RL3
0d75e0  mov r13,r12
0d75e2  add r12,#0x1
0d75e4  movb [r13],RL3
0d75e6  mov r13,r12
0d75e8  add r12,#0x1
0d75ea  movb [r13],0x8011
0d75ee  mov r13,r12
0d75f0  add r12,#0x1
0d75f2  movb [r13],0x8010
0d75f6  mov r13,r12
0d75f8  add r12,#0x1
0d75fa  movb [r13],RL3
0d75fc  mov r13,r12
0d75fe  add r12,#0x1
0d7600  movb [r13],RL3
0d7602  mov r13,r12
0d7604  add r12,#0x1
0d7606  movb [r13],0x3ee1
0d760a  mov r13,r12
0d760c  add r12,#0x1
0d760e  movb [r13],0x3ee0
0d7612  mov r12,#0xb
0d7614  mov 0xf428,r12
0d7618  rets
*/
