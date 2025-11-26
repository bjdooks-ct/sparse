
struct ts1 { };

extern void pf(char *msg, ...)
  __attribute__((format (printf, 1, 2)))
  __attribute__((format_extend (1, 2, "pi", int *, "pt", struct ts1 *)));


/* tests for linux kenrel type formatting */
typedef unsigned long long ptrdiff_t;
typedef unsigned int time64_t;
typedef unsigned int netdev_features_t;
struct resource;
struct range;
struct sockaddr;
struct dentry;
struct va_format;
struct device_node;
struct fw_node;
struct rtc_time;
struct clk;

// %pe - pointer error or normal pointer
// %p[SsB] - pointer to some sort of symbol
// %pks %pus - bpf print of a string
// %t[dx] - prints a ptrdiff_t
// %p[rR] - prints a struct resource *
// %pad - prints dma_addr_t
// %pM,%pMR,%pMF,%pm,%pmR - MAC-FDDI (pointer to u8 *)
// %pI4, %pi4, %p[Ii]4[hnbl] - IPv4 addr (as?)
// %pI6, %pi6, %pI6C - IPv6 addr (as?)
// %pIS %piS, $%pISc, %p[Ii]S[pfschnbl] - pointer to struct sockaddr
// %pd{,2,3,4}, %pD{,2,3,4}  - point to struct dentry 
// %pg - block_device name
// %pV - struct va-format pointer
// %pOF %pOF[fnpPcCF] - struct device_node *
// %pfw[fP] - struct fw_node *
// %ptR - struct rtc_time  ?pointer  todo
// %ptt - time64_t ?pointer  todo
// %pC - struct clk *
// %pb %pbl - bitmap ? todo
// %pGp %pGg  %pGv  flags bitfield todo
// %pNF netdev_features_t (ptr?) todo
// %p4cc - v4l2/drm fourcc code  todo
// %p4c[h[R]lb] generic fourcc code todo
// %pA - rust for core::fmt::Arguments t9dodo
extern void printk(char *msg, ...)
   __attribute__((format (printf, 1, 2)))
  __attribute__((format_extend (1, 2,
				"td", ptrdiff_t, "tx", ptrdiff_t,
				"pra", struct range *,
				"pr", struct resource *, "pR", struct resource *,
				"pad", dma_addr_t,
				"pIS", struct sockaddr *,
				"piS", struct sockaddr *, // todo a better match
				"pd", struct dentry *,
				"pD", struct dentry *,
				"pV", struct va_format *,
				"pOF", struct device_node *,
				"pfw", struct fw_node *,
				"pC", struct clk *)));
 
static void test(void) {
  struct ts1 ts1;
  int i;
  
  pf("%pi", &i);
  pf("%pt", &ts1);
  pf("%pi %pt", &i, &ts1);
  
  pf("%pi", &ts1);
  pf("%pt", &i);
  pf("%pi %pt", &ts1, &i);
}

static void kernel_test(void) {
  struct clk *clk;
  struct resource *res;

  printk("%pC\n", clk);
  printk("%pR\n", res);
}

/*
 * check-name: variadic formatting test position checking types
 * check-command: sparse -Wformat $file
 * check-known-to-fail
 *
 * check-error-start
 * check-error-end
 *
 */
