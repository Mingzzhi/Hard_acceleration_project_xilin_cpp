#include "srcnn.h"
#include <algorithm>
#include <cstring>

//void loading_weight1(param_t conv1_weights[N1][N0][F1][F1],param_t conv1_biases[N1],param_t localweight_conv[N1][N0][F1][F1],param_t localbiase_conv[N1])
//{
//	for(int fe=0;fe<N1;fe++){
//		for(int fen=0;fen<N0;fen++){
//
//			for(int h=0;h<F1;h++){
//
//				for(int w=0;w<F1;w++){
//					memcpy(localweight_conv,(const param_t *)&conv1_weights[fe][fen][h][w],N1*N0*F1*F1*sizeof(param_t) );
//				}
//
//			}
//		}
//        memcpy(localbiase_conv,(const param_t *)&conv1_weights[fe],N1*sizeof(param_t) );
//
//	}
//}
// implements conv1 layer of SRCNN
void conv1_tiled(ftmap_t input_ftmap[N0][H][W],
           param_t conv1_weights[N1][N0][F1][F1],
           param_t conv1_biases[N1],
           ftmap_t output_ftmap[N1][H][W])
{
#pragma HLS INTERFACE mode=m_axi port=input_ftmap depth=N0*H*W bundle=input_ftmap offset=slave
#pragma HLS INTERFACE mode=m_axi port=conv1_weights depth=N1*N0*H*W bundle=conv1_weights offset=slave
#pragma HLS INTERFACE mode=m_axi port=conv1_biases depth=N1 bundle=conv1_weights offsets=slave
#pragma HLS INTERFACE mode=m_axi port=output_ftmap depth=N1*H*W bundle=output_ftmap offset=slave
#pragma HLS INTERFACE mode=s_axilite port=return

	ftmap_t tiled_ouput[N1][F1][F1]={0};
    ftmap_t tiled_image_input[N0][F1][F1];

	static param_t localweight_conv[N1][N0][F1][F1];
	static param_t localbiase_conv[N1];

	//loading_weight1(conv1_weights,conv1_biases, localweight_conv,localbiase_conv);

	param_t temp_sum=0;
	const int padding=(F1/2);

	int TN=17;

	int tem_inh;
	int tem_inw;
    int tile_inh;
    int tile_inw;
    int Real_inh=0;
    int Real_inw=0;

	Out_loop_H:
	for(int row=0;row<H;row+=TN){

		Out_loop1_W:
		for(int col=0;col<W;col+=TN){
			tiled_ouput[N1][F1][F1] ={0};
            tile_inh=0;
            tile_inw=0;    
            Out_loop_tile:
            for(int ti_f=0;ti_f<N1;ti_f++ ){

                Out_looptiled_H:
                for(int ti_j=0;ti_j<TN;ti_j++){

                    out_looptiled_W:
                    for(int ti_k=0;ti_k<TN;ti_k++){
                        temp_sum=0;

                        In_loop_til:
                        for(int ti_l=0;ti_l<N0;ti_l++ ){

                            kernel_loop_til:
                            for(int ke=0;ke<F1;ke++ ){
                                kernel_looptil:
                                for(int ken=0;ken<F1;ken++ ){
                                    tile_inh=ti_j+ke;
                                    tile_inw=ti_k+ken;
                                    Real_inh=tile_inh+row;
                                    Real_inw=tile_inw+col;
                                    tem_inh=std::max(std::min(Real_inh-padding,H-1) ,0);
                                    tem_inw=std::max(std::min(Real_inw-padding,W-1) ,0);
                                    temp_sum+=conv1_weights[ti_f][ti_l][ke][ken]*input_ftmap[ti_l][tem_inh][tem_inw];
                                }
                            }
                        }
                        temp_sum+=conv1_biases[ti_f];
                        output_ftmap[ti_f][row+ti_j][col+ti_k]=temp_sum >0 ? temp_sum :0;
                    }
                }
            }
		}
	}
			
}




