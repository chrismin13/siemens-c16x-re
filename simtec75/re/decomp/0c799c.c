// sys_wdm_qa_pack_ans @ 0c799c  (150 bytes)

/* packs synthetic status flags into 0xE130 and computes 16-bit XOR checksum answer 0xE7C4 for
   external watchdog exchange 099b88 */

void sys_wdm_qa_pack_ans(void)

{
  v_wdm_qa_status =
       ((v_wdm_qa_flags & 0x800) >> 0xb) << 5 | ((v_wdm_qa_flags & 0x1000) >> 0xc) << 6 |
       ((v_wdm_qa_flags & 0x2000) >> 0xd) << 7 | ((v_wdm_qa_flags & 0x4000) >> 0xe) << 10 |
       (v_wdm_qa_flags >> 0xf) << 0xb | (v_mon_enable & 1) << 0xc | ((v_mon_enable & 2) >> 1) << 0xd
       | ((v_mon_enable & 4) >> 2) << 0xe | ((v_mon_enable & 8) >> 3) << 0xf | v_wdm_qa_status & 799
  ;
  v_wdm_qa_answer =
       ((ushort)v_wdm_qa_perm_f._1_1_ - (ushort)v_wdm_qa_act_tq) + (ushort)v_wdm_qa_perm_raw +
       (ushort)DAT_00caa9 + (ushort)v_wdm_qa_tq_deb + (ushort)v_wdm_qa_cut_deb * 0x100 ^
       v_wdm_qa_status & 0xff00;
  return;
}


/* ---- disassembly ----
0c799c  mov r12,#0x0
0c799e  bmov r12.0x0,0xfd5a.0xb
0c79a2  shl r12,#0x5
0c79a4  mov r13,#0x0
0c79a6  bmov r13.0x0,0xfd5a.0xc
0c79aa  shl r13,#0x6
0c79ac  or r12,r13
0c79ae  mov r13,#0x0
0c79b0  bmov r13.0x0,0xfd5a.0xd
0c79b4  shl r13,#0x7
0c79b6  or r12,r13
0c79b8  mov r13,#0x0
0c79ba  bmov r13.0x0,0xfd5a.0xe
0c79be  shl r13,#0xa
0c79c0  or r12,r13
0c79c2  mov r13,#0x0
0c79c4  bmov r13.0x0,0xfd5a.0xf
0c79c8  shl r13,#0xb
0c79ca  or r12,r13
0c79cc  mov r13,#0x0
0c79ce  bmov r13.0x0,0xfd5c.0x0
0c79d2  shl r13,#0xc
0c79d4  or r12,r13
0c79d6  mov r13,#0x0
0c79d8  bmov r13.0x0,0xfd5c.0x1
0c79dc  shl r13,#0xd
0c79de  or r12,r13
0c79e0  mov r13,#0x0
0c79e2  bmov r13.0x0,0xfd5c.0x2
0c79e6  shl r13,#0xe
0c79e8  or r12,r13
0c79ea  mov r13,#0x0
0c79ec  bmov r13.0x0,0xfd5c.0x3
0c79f0  shl r13,#0xf
0c79f2  or r12,r13
0c79f4  mov r13,0xe130
0c79f8  and r13,#0x31f
0c79fc  or r12,r13
0c79fe  mov 0xe130,r12
0c7a02  movbz r13,0xe133
0c7a06  movbz r14,0xcaab
0c7a0a  sub r13,r14
0c7a0c  movbz r14,0xcaa8
0c7a10  add r13,r14
0c7a12  movbz r14,0xcaa9
0c7a16  add r13,r14
0c7a18  movbz r14,0xcab5
0c7a1c  add r13,r14
0c7a1e  movbz r14,0xcab6
0c7a22  shl r14,#0x8
0c7a24  add r13,r14
0c7a26  and r12,#0xff00
0c7a2a  xor r13,r12
0c7a2c  mov 0xe7c4,r13
0c7a30  rets
*/
