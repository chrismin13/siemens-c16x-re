// obd_fuel_sys_status_fmt @ 0bdb3c  (82 bytes)

/* Maps fuel system status code 1..9 (0x01..0x09) to output byte, else 0 (Mode $01 PID $03) */

void obd_fuel_sys_status_fmt(undefined1 param_1,ushort param_2)

{
  switch(param_1) {
  case 1:
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_1;
    return;
  case 2:
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_1;
    return;
  case 3:
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_1;
    return;
  case 4:
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_1;
    return;
  case 5:
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_1;
    return;
  case 6:
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_1;
    return;
  case 7:
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_1;
    return;
  case 8:
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_1;
    return;
  case 9:
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = param_1;
    return;
  default:
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0;
    return;
  }
}


/* ---- disassembly ----
0bdb3c  mov r4,r12
0bdb3e  subb RL4,#0x1
0bdb40  cmpb RL4,#0x8
0bdb44  default: jmpr cc_UGT,0x0bdb88
0bdb46  movbz r4,RL4
0bdb48  shl r4,#0x1
0bdb4a  add r4,#0x7062
0bdb4e  mov r4,[r4]
0bdb50  switchD: jmpi cc_UC,[r4]
0bdb52  caseD_1: mov r4,r12
0bdb54  movb [r13],RL4
0bdb56  rets
0bdb58  caseD_2: mov r4,r12
0bdb5a  movb [r13],RL4
0bdb5c  rets
0bdb5e  caseD_3: mov r4,r12
0bdb60  movb [r13],RL4
0bdb62  rets
0bdb64  caseD_4: mov r4,r12
0bdb66  movb [r13],RL4
0bdb68  rets
0bdb6a  caseD_5: mov r4,r12
0bdb6c  movb [r13],RL4
0bdb6e  rets
0bdb70  caseD_6: mov r4,r12
0bdb72  movb [r13],RL4
0bdb74  rets
0bdb76  caseD_7: mov r4,r12
0bdb78  movb [r13],RL4
0bdb7a  rets
0bdb7c  caseD_8: mov r4,r12
0bdb7e  movb [r13],RL4
0bdb80  rets
0bdb82  caseD_9: mov r4,r12
0bdb84  movb [r13],RL4
0bdb86  rets
0bdb88  LAB_0bdb88: movb RL4,#0x0
0bdb8a  movb [r13],RL4
0bdb8c  rets
*/
