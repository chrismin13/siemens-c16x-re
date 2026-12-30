// kwp_rid_stop_common @ 0a2806  (1 bytes)

/* *GAP* KWP $32 common stop-routine handler (table 0x9131C[0/1/3]): aborts active routine &
   triggers task 0x4D (0a2866) */

void kwp_rid_stop_common(void)

{
  byte bVar1;
  ushort uVar2;
  
  DAT_00f832 = 0;
  bVar1 = v_kwp_rid_idx;
  diag_io_seq_test_svc(1,*(undefined1 *)((uint3)((ushort)bVar1 * 0xe) + 0x9131d));
  Ram00f7e8 = 4;
  v_kwp_nrc = 0x23;
  uVar2 = v_kwp_flags;
  v_kwp_flags = uVar2 | 0x800;
  return;
}


/* ---- disassembly ----
*/
