// kwp_svc_23_read_mem @ 0a1736  (1 bytes)

/* *GAP* KWP2000 $23 ReadMemoryByAddress handler (0x91866[7]): validates 32-bit range against access
   map 0x91354 via 0a224a and reads memory into $63 response */

short kwp_svc_23_read_mem(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined2 uVar7;
  undefined1 extraout_RL4;
  short sVar8;
  short sVar9;
  
  sVar8 = v_kwp_buf_ptr;
  kwp_memcpy_rev(0xc119,sVar8 + 1,4);
  DAT_00c11c = 0;
  sVar8 = v_kwp_buf_ptr;
  kwp_memcpy_rev(0xc11b,sVar8 + 5,2);
  uVar1 = DAT_00c11a;
  sVar8 = DAT_00c11c;
  if (sVar8 != 0 || uVar1 >= 0x87) {
    v_kwp_nrc = 0x31;
    return sVar8 - (ushort)(uVar1 < 0x87);
  }
  uVar1 = DAT_00c116;
  uVar2 = DAT_00c118;
  if (0xe < uVar2 && (uVar2 != 0xf || 0x4f < uVar1)) {
    uVar2 = DAT_00c116;
    sVar8 = DAT_00c118;
    uVar6 = DAT_00c11a;
    uVar1 = uVar2 + uVar6;
    sVar9 = DAT_00c11c;
    uVar2 = sVar8 + sVar9 + (ushort)CARRY2(uVar2,uVar6);
    if (uVar2 - 0xf == (ushort)(uVar1 < 0xd0) && uVar1 == 0xd0 ||
        (uVar2 < 0xf || uVar2 == 0xf && uVar1 < 0xd0)) {
      sVar9 = DAT_00c116;
      uVar1 = DAT_00c118;
      sVar8 = (uVar1 - 0x1f) - (ushort)(sVar9 != -1);
      if (sVar8 == 0 && sVar9 == -1 || (uVar1 < 0x1f || uVar1 == 0x1f && sVar9 != -1)) {
        v_kwp_nrc = 0;
        goto code_r0x0a17bc;
      }
    }
  }
  sVar8 = kwp_mem_range_check(4,0x31);
  v_kwp_nrc = extraout_RL4;
code_r0x0a17bc:
  cVar3 = v_kwp_nrc;
  if (cVar3 != '\0') {
    return sVar8;
  }
  v_kwp_tx_buf = 99;
  uVar4 = DAT_00c116;
  uVar5 = DAT_00c118;
  uVar7 = DAT_00c11a;
  sVar9 = lib_rt_memcpy_huge_to_near(0xc171,uVar4,uVar5,uVar7);
  v_kwp_nrc = 0xff;
  sVar8 = DAT_00c11a;
  v_kwp_tx_len = sVar8 + 1;
  uVar1 = v_kwp_flags;
  v_kwp_flags = uVar1 | 0x20;
  return sVar9;
}


/* ---- disassembly ----
*/
