#ifndef __APP_MU_TO_FPGA_CFG_H_
#define __APP_MU_TO_FPGA_CFG_H_ 1

#define		FPGA_SV_COEFF_ENLARGE_TIME		(65536.0f)					//给FPGA插值系数扩大倍数 左移16位

void init_spi_fpga_resamp_prog(spi_mu_resamp_cfg_t *p_spi_mu_resamp_cfg);
void init_spi_fpga_send_port_prog(spi_mu_send_port_cfg_t *p_spi_mu_send_port_cfg);

#endif
