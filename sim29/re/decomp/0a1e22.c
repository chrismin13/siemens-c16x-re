// kwp_svc_34_req_dl @ 0a1e22  (1 bytes)

/* *GAP* KWP2000 $34 RequestDownload handler (0x91866[14], session 2, sec 0x06): validates
   destination range via 0a224a and prepares transfer state */

void kwp_svc_34_req_dl(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  char cVar4;
  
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
    cVar4 = kwp_mem_range_check(0x18,0x31);
    v_kwp_nrc = cVar4;
    if (cVar4 == '\0') {
      v_kwp_pend_sub = 0x34;
      kwp_bootloader_req();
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
