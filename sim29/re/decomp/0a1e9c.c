// kwp_svc_35_req_ul @ 0a1e9c  (1 bytes)

/* *GAP* KWP2000 $35 RequestUpload handler (0x91866[15], session 2, sec 0x06): validates source
   address/length via 0a224a and initializes upload block state 0xC074..0xC07A */

void kwp_svc_35_req_ul(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  char cVar5;
  
  sVar3 = v_kwp_buf_ptr;
  if (*(char *)((uint3)(sVar3 + 5U & 0x3fff) + 0xf0000) == '\0') {
    kwp_memcpy_rev(0xc077,sVar3 + 1,4);
    uVar1 = DAT_00c074;
    uVar2 = DAT_00c076;
    DAT_00c116 = uVar1;
    DAT_00c118 = uVar2;
    DAT_00c07a._1_1_ = 0;
    sVar3 = v_kwp_buf_ptr;
    kwp_memcpy_rev(0xc07a,sVar3 + 6,3);
    uVar1 = DAT_00c078;
    uVar2 = DAT_00c07a;
    DAT_00c11a = uVar1;
    DAT_00c11c = uVar2;
    uVar1 = v_kwp_flags;
    if (((byte)((ushort)uVar1 >> 8) & 2) == 2) {
      v_kwp_nrc = 0x22;
      return;
    }
    cVar5 = kwp_mem_range_check(4,0x31);
    v_kwp_nrc = cVar5;
    if (cVar5 == '\0') {
      uVar4 = v_kwp_flags;
      v_kwp_flags = uVar4 | 0x200;
      uVar4 = v_kwp_xfer_flags;
      v_kwp_xfer_flags = uVar4 & 0xfffe;
      v_kwp_nrc = 0xff;
      v_kwp_tx_len = 1;
      v_kwp_tx_buf = 0x75;
      uVar4 = v_kwp_flags;
      v_kwp_flags = uVar4 | 0x20;
      return;
    }
  }
  else {
    v_kwp_nrc = 0x31;
  }
  return;
}


/* ---- disassembly ----
*/
