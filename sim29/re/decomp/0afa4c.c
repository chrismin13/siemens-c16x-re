// obd_dtc_freeze_or_clr @ 0afa4c  (70 bytes)

/* Diag control (called by 0a1fea): param==1 sets freeze/inhibit bit 0xFD34.14; else clears bit &
   deletes all slots with slot_status bit 6 via 0b03dc */

void obd_dtc_freeze_or_clr(undefined2 param_1)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = v_obd_dtc_slot_cnt;
  if ((char)param_1 == '\x01') {
    uVar1 = v_mon_reaction_flags;
    v_mon_reaction_flags = uVar1 | 0x4000;
  }
  else {
    uVar1 = v_mon_reaction_flags;
    v_mon_reaction_flags = uVar1 & 0xbfff;
    while (bVar2 != 0) {
      bVar2 = bVar2 - 1;
      if ((*(ushort *)((uint3)((ushort)bVar2 * 10 + 0xc3ee & 0x3fff) + 0xf0000) & 0x40) != 0) {
        obd_dtc_clear_id_or_all
                  (*(undefined2 *)((uint3)((ushort)bVar2 * 10 + 0xc3ec & 0x3fff) + 0xf0000),param_1)
        ;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0afa4c  mov [-r0],r12
0afa4e  mov [-r0],r9
0afa50  mov [-r0],r6
0afa52  movb RL6,0xc3d0
0afa56  mov r4,r12
0afa58  cmpb RL4,#0x1
0afa5a  jmpr cc_NE,0x0afa60
0afa5c  bset 0xfd34.0xe
0afa5e  jmpr cc_UC,0x0afa8a
0afa60  LAB_0afa60: bclr 0xfd34.0xe
0afa62  jmpr cc_UC,0x0afa86
0afa64  LAB_0afa64: subb RL6,#0x1
0afa66  mov r9,#0xc3ea
0afa6a  movbz r4,RL6
0afa6c  mov r5,r4
0afa6e  shl r5,#0x2
0afa70  add r5,r4
0afa72  shl r5,#0x1
0afa74  add r9,r5
0afa76  mov r4,[r9+#0x4]
0afa7a  jnb r4.0x6,0x0afa86
0afa7e  mov r12,[r9+#0x2]
0afa82  calls 0x0b03dc
0afa86  LAB_0afa86: cmpb RL6,#0x0
0afa88  jmpr cc_NE,0x0afa64
0afa8a  LAB_0afa8a: mov r6,[r0+]
0afa8c  mov r9,[r0+]
0afa8e  add r0,#0x2
0afa90  rets
*/
