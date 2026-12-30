// obd_fault_slot_dispatch @ 0b050c  (152 bytes)

/* Called by 0ae28c/0ae4fc/0b15ae/0b1604: allocates/evicts (0b0f8a/0b05a4) and updates (0b0634) DTC
   slot on event==2, advances MIL via 0b01e0, clears trip bit via 0b1662 */

void obd_fault_slot_dispatch(short param_1,short param_2)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  
  if (param_2 == 2) {
    bVar3 = v_obd_dtc_slot_cnt;
    if ((bVar3 < 10) ||
       ((*(ushort *)
          ((uint3)(*(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231c) & 0x3fff) + 0xf0000) & 0x80)
        != 0)) {
      obd_slot_create_or_upd(param_1);
    }
    else {
      uVar1 = v_mon_reaction_flags;
      if (((uVar1 & 0x4000) == 0) && (cVar2 = obd_slot_pick_evict(param_1), cVar2 != -1)) {
        obd_slot_delete_compact(cVar2);
        obd_slot_create_or_upd(param_1);
      }
    }
  }
  uVar1 = *(ushort *)
           ((uint3)(*(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231c) & 0x3fff) + 0xf0000);
  if ((((param_2 == 2) || (param_2 == 1)) && ((uVar1 & 0x80) != 0)) &&
     (bVar3 = obd_slot_find_by_id(param_1), bVar3 < 10)) {
    obd_slot_mil_inc_eval(bVar3);
  }
  if ((uVar1 & 0x40) != 0) {
    obd_dtc_trip_clr_one(param_1);
  }
  return;
}


/* ---- disassembly ----
0b050c  mov [-r0],r9
0b050e  mov [-r0],r8
0b0510  mov [-r0],r6
0b0512  sub r0,#0x2
0b0514  mov r8,r13
0b0516  mov r9,r12
0b0518  cmp r8,#0x2
0b051a  jmpr cc_NE,0x0b055e
0b051c  movb RL4,0xc3d0
0b0520  cmpb RL4,#0xa
0b0524  jmpr cc_C,0x0b0538
0b0526  mov r4,r9
0b0528  shl r4,#0x2
0b052a  add r4,r9
0b052c  shl r4,#0x1
0b052e  mov r5,[r4+#0x631c]
0b0532  mov r4,[r5]
0b0534  jnb r4.0x7,0x0b0540
0b0538  LAB_0b0538: mov r12,r9
0b053a  calls 0x0b0634
0b053e  jmpr cc_UC,0x0b055e
0b0540  LAB_0b0540: jb 0xfd34.0xe,0x0b055e
0b0544  mov r12,r9
0b0546  calls 0x0b0f8a
0b054a  movb RL6,RL4
0b054c  cmpb RL6,#0xff
0b0550  jmpr cc_EQ,0x0b055e
0b0552  movbz r12,RL6
0b0554  calls 0x0b05a4
0b0558  mov r12,r9
0b055a  calls 0x0b0634
0b055e  LAB_0b055e: mov r4,r9
0b0560  shl r4,#0x2
0b0562  add r4,r9
0b0564  shl r4,#0x1
0b0566  mov r5,[r4+#0x631c]
0b056a  mov [r0],[r5]
0b056c  cmp r8,#0x2
0b056e  jmpr cc_EQ,0x0b0574
0b0570  cmp r8,#0x1
0b0572  jmpr cc_NE,0x0b058e
0b0574  LAB_0b0574: mov r4,[r0]
0b0576  jnb r4.0x7,0x0b058e
0b057a  mov r12,r9
0b057c  calls 0x0b04e2
0b0580  movb RL6,RL4
0b0582  cmpb RL6,#0xa
0b0586  jmpr cc_NC,0x0b058e
0b0588  movbz r12,RL6
0b058a  calls 0x0b01e0
0b058e  LAB_0b058e: mov r4,[r0]
0b0590  jnb r4.0x6,0x0b059a
0b0594  mov r12,r9
0b0596  calls 0x0b1662
0b059a  LAB_0b059a: add r0,#0x2
0b059c  mov r6,[r0+]
0b059e  mov r8,[r0+]
0b05a0  mov r9,[r0+]
0b05a2  rets
*/
