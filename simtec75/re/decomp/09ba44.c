// can2_hw_request @ 09ba44  (360 bytes)

/* CAN2 controller driver, state 0xFBB0: 0 off, 0x20 running, 0x30 bus-off. Codes 0x1A set up, 0x1B
   off, 0x12 send directly, 0x13 send through the queue, 0x1C bus status, 0x19 set up again (in
   bus-off). Code 0 = look at the interrupt notes 0xF7D6: bit 0 sent, 1 received, 2 bus-off, 3
   bus-off over; asks for another run of event 12 while something is left. Wrong codes count 0xCC56
   (09ba44) */

undefined1 can2_hw_request(ushort param_1)

{
  char cVar1;
  ushort uVar2;
  char cVar3;
  undefined1 unaff_RL6;
  
  cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
  cVar3 = cVar1;
  if (cVar1 == '\0') {
    uVar2 = param_1 + 2;
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) & 4) != 0) {
      cVar3 = '\f';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) & 2) != 0) {
      cVar3 = '\n';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) & 1) != 0) {
      cVar3 = '\v';
    }
    if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) & 8) != 0) {
      cVar3 = '\r';
    }
  }
  if (v_can2_hw_state == 0) {
    if (cVar3 == '\x1a') {
      v_can2_hw_state = 0x20;
      can2_hw_init_entry();
      goto LAB_09bb90;
    }
  }
  else if (v_can2_hw_state == 0x20) {
    if (cVar3 == '\x1b') {
LAB_09bb4a:
      v_can2_hw_state = 0;
      can2_hw_offline(param_1);
      goto LAB_09bb90;
    }
    if (cVar3 == '\x12') {
      unaff_RL6 = can2_msgobj_write(param_1);
      goto LAB_09bb90;
    }
    if (cVar3 == '\x13') {
      unaff_RL6 = can2_tx_queue(param_1);
      goto LAB_09bb90;
    }
    if (cVar3 == '\x1c') {
LAB_09bb5c:
      unaff_RL6 = can2_busoff_status(param_1);
      goto LAB_09bb90;
    }
    if (cVar3 == '\v') {
      unaff_RL6 = can2_tx_confirmation(param_1);
      goto LAB_09bb90;
    }
    if (cVar3 == '\n') {
      unaff_RL6 = can2_rx_frame_indication(param_1);
      goto LAB_09bb90;
    }
    if (cVar3 == '\f') {
      v_can2_hw_state = 0x30;
      goto LAB_09bb6e;
    }
    if (cVar3 == '\r') {
      CC11IC = CC11IC & 0xffbf;
      *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) & 0xf7;
      goto LAB_09bb86;
    }
  }
  else if (v_can2_hw_state == 0x30) {
    if (cVar3 == '\x1b') goto LAB_09bb4a;
    if (cVar3 == '\x19') {
      can2_hw_init();
      goto LAB_09bb90;
    }
    if (cVar3 == '\x1c') goto LAB_09bb5c;
    if (cVar3 == '\r') {
      v_can2_hw_state = 0x20;
LAB_09bb6e:
      unaff_RL6 = can2_err_indication(param_1);
      goto LAB_09bb90;
    }
    if (cVar3 == '\f') {
      CC11IC = CC11IC & 0xffbf;
      *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) & 0xfb;
LAB_09bb86:
      CC11IC = CC11IC | 0x40;
      goto LAB_09bb90;
    }
  }
  DAT_00cc56 = DAT_00cc56 + '\x01';
LAB_09bb90:
  if ((cVar1 == '\0') && (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) != '\0')) {
    v_sched_evt_overrun =
         v_sched_evt_overrun & 0xefff | v_sched_evt_overrun & 0x1000 | v_sched_evt_pend & 0x1000;
    v_sched_evt_pend = v_sched_evt_pend & 0xefff | v_sched_evt_enable & 0x1000;
  }
  return unaff_RL6;
}


/* ---- disassembly ----
09ba44  mov [-r0],r8
09ba46  mov [-r0],r7
09ba48  mov [-r0],r6
09ba4a  mov r8,r12
09ba4c  movb RL7,[r8]
09ba4e  movb RL1,RL7
09ba50  cmpb RL7,#0x0
09ba52  jmpr cc_NE,0x09ba78
09ba54  mov r12,r8
09ba56  add r12,#0x2
09ba58  movb RL2,[r12]
09ba5a  jnb r2.0x2,0x09ba60
09ba5e  movb RL1,#0xc
09ba60  LAB_09ba60: movb RL2,[r12]
09ba62  jnb r2.0x1,0x09ba68
09ba66  movb RL1,#0xa
09ba68  LAB_09ba68: movb RL2,[r12]
09ba6a  jnb r2.0x0,0x09ba70
09ba6e  movb RL1,#0xb
09ba70  LAB_09ba70: movb RL2,[r12]
09ba72  jnb r2.0x3,0x09ba78
09ba76  movb RL1,#0xd
09ba78  LAB_09ba78: mov r12,0xfbb0
09ba7c  jmpr cc_EQ,0x09ba90
09ba7e  cmp r12,#0x20
09ba82  jmpr cc_EQ,0x09baa8
09ba84  cmp r12,#0x30
09ba88  jmpa cc_EQ,0x09bb2a
09ba8c  jmpa cc_UC,0x09bb8c
09ba90  LAB_09ba90: cmpb RL1,#0x1a
09ba94  jmpa cc_NE,0x09bb8c
09ba98  mov r12,#0x20
09ba9c  mov 0xfbb0,r12
09baa0  calls 0x09bbac
09baa4  jmpa cc_UC,0x09bb90
09baa8  LAB_09baa8: cmpb RL1,#0x1b
09baac  jmpa cc_EQ,0x09bb4a
09bab0  cmpb RL1,#0x12
09bab4  jmpr cc_EQ,0x09bae0
09bab6  cmpb RL1,#0x13
09baba  jmpr cc_EQ,0x09baec
09babc  cmpb RL1,#0x1c
09bac0  jmpa cc_EQ,0x09bb5c
09bac4  cmpb RL1,#0xb
09bac8  jmpr cc_EQ,0x09baf8
09baca  cmpb RL1,#0xa
09bace  jmpr cc_EQ,0x09bb04
09bad0  cmpb RL1,#0xc
09bad4  jmpr cc_EQ,0x09bb10
09bad6  cmpb RL1,#0xd
09bada  jmpr cc_EQ,0x09bb1a
09badc  jmpa cc_UC,0x09bb8c
09bae0  LAB_09bae0: mov r12,r8
09bae2  calls 0x09bcda
09bae6  movb RL6,RL4
09bae8  jmpa cc_UC,0x09bb90
09baec  LAB_09baec: mov r12,r8
09baee  calls 0x09bd06
09baf2  movb RL6,RL4
09baf4  jmpa cc_UC,0x09bb90
09baf8  LAB_09baf8: mov r12,r8
09bafa  calls 0x09bdc6
09bafe  movb RL6,RL4
09bb00  jmpa cc_UC,0x09bb90
09bb04  LAB_09bb04: mov r12,r8
09bb06  calls 0x09be14
09bb0a  movb RL6,RL4
09bb0c  jmpa cc_UC,0x09bb90
09bb10  LAB_09bb10: mov r6,#0x30
09bb14  mov 0xfbb0,r6
09bb18  jmpr cc_UC,0x09bb6e
09bb1a  LAB_09bb1a: extr #0x1
09bb1c  bclr 0xff8e.0x6
09bb1e  mov r12,r8
09bb20  add r12,#0x2
09bb22  movb RL1,[r12]
09bb24  bclr r1.0x3
09bb26  movb [r12],RL1
09bb28  jmpr cc_UC,0x09bb86
09bb2a  LAB_09bb2a: cmpb RL1,#0x1b
09bb2e  jmpr cc_EQ,0x09bb4a
09bb30  cmpb RL1,#0x19
09bb34  jmpr cc_EQ,0x09bb56
09bb36  cmpb RL1,#0x1c
09bb3a  jmpr cc_EQ,0x09bb5c
09bb3c  cmpb RL1,#0xd
09bb40  jmpr cc_EQ,0x09bb66
09bb42  cmpb RL1,#0xc
09bb46  jmpr cc_EQ,0x09bb78
09bb48  jmpr cc_UC,0x09bb8c
09bb4a  LAB_09bb4a: mov 0xfbb0,0xff1c
09bb4e  mov r12,r8
09bb50  calls 0x09bcc8
09bb54  jmpr cc_UC,0x09bb90
09bb56  LAB_09bb56: calls 0x09bbba
09bb5a  jmpr cc_UC,0x09bb90
09bb5c  LAB_09bb5c: mov r12,r8
09bb5e  calls 0x09bd86
09bb62  movb RL6,RL4
09bb64  jmpr cc_UC,0x09bb90
09bb66  LAB_09bb66: mov r6,#0x20
09bb6a  mov 0xfbb0,r6
09bb6e  LAB_09bb6e: mov r12,r8
09bb70  calls 0x09beb6
09bb74  movb RL6,RL4
09bb76  jmpr cc_UC,0x09bb90
09bb78  LAB_09bb78: extr #0x1
09bb7a  bclr 0xff8e.0x6
09bb7c  mov r12,r8
09bb7e  add r12,#0x2
09bb80  movb RL1,[r12]
09bb82  bclr r1.0x2
09bb84  movb [r12],RL1
09bb86  LAB_09bb86: extr #0x1
09bb88  bset 0xff8e.0x6
09bb8a  jmpr cc_UC,0x09bb90
09bb8c  LAB_09bb8c: subb 0xcc56,0xff1e
09bb90  LAB_09bb90: cmpb RL7,#0x0
09bb92  jmpr cc_NE,0x09bba2
09bb94  movb RL7,[r8+#0x2]
09bb98  jmpr cc_EQ,0x09bba2
09bb9a  bor 0xfdf8.0xc,0xfdf4.0xc
09bb9e  bmov 0xfdf4.0xc,0xfdf6.0xc
09bba2  LAB_09bba2: movb RL4,RL6
09bba4  mov r6,[r0+]
09bba6  mov r7,[r0+]
09bba8  mov r8,[r0+]
09bbaa  rets
*/
