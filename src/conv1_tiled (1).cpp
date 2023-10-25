#include "srcnn.h"
#include <algorithm>
#include <cstring>

void loading_weight1(param_t conv1_weights[N1][N0][F1][F1],param_t conv1_biases[N1],param_t localweight_conv[N1][N0][F1][F1],param_t localbiase_conv[N1])
{
	for(int fe=0;fe<N1;fe++){
		for(int fen=0;fen<N0;fen++){

			for(int h=0;h<F1;h++){

				
				memcpy(&localweight_conv[fe][fen][h][0],(const param_t*) &conv1_weights[fe][fen][h],sizeof(param_t)*F1 );

			}
		}
        

	}
    memcpy(localbiase_conv,(const param_t *)&conv1_biases[0],sizeof(param_t)*N1 );
}
void Storting_output1(ftmap_t output_ftmap[N1][H][W],ftmap_t tiled_ouput[N1][TN1_O][TN1_O],int ROW,int COL)
{
    //TN is tiling size
	for(int fe=0;fe<N1;fe++){
        for(int h=0;h<TN1_O;h++){
        
            //memset(&output_ftmap[fe][ROW+h][COL],0,TN1_O*sizeof(ftmap_t));
            memcpy(&output_ftmap[fe][ROW+h][COL],&tiled_ouput[fe][h],TN1_O*sizeof(ftmap_t) );
        

        }
	}
}

void loading_Input1(ftmap_t tiled_image_input[N0][TN1_I][TN1_I],ftmap_t input_ftmap[N0][H][W],int row, int col, int padding )
{
    int tem_inh;
    int tem_inw;
    if (( row-padding>=0 ) && (col-padding>=0)&&( row-padding+TN1_I<=H-1)&& ( col-padding+TN1_I<=W-1) ){
        for (int fea=0; fea<N0;fea++){
            for( int k=0; k<TN1_I;k++){
                memcpy(&tiled_image_input[fea][k][0],(const param_t *)&input_ftmap[fea][row+k-padding][col-padding],sizeof(param_t)*TN1_I);
            }
        }
    }else{
        for (int fea=0; fea<N0;fea++){
            for( int i=0; i<TN1_I;i++){
                for( int j=0; j<TN1_I;j++){
                    tem_inh=std::max(std::min(row-padding+i,H-1) ,0);
                    tem_inw=std::max(std::min(col-padding+j,H-1) ,0);
                    tiled_image_input[fea][i][j]=input_ftmap[fea][tem_inh][tem_inw];
                }
          
            }
        }
    }
}

// implements conv1 layer of SRCNN
void conv1_tiled(ftmap_t input_ftmap[N0][H][W],
           param_t conv1_weights[N1][N0][F1][F1],
           param_t conv1_biases[N1],
           ftmap_t output_ftmap[N1][H][W])
{
#pragma HLS INTERFACE mode=m_axi port=input_ftmap depth=N0*H*W bundle=input_ftmap offset=slave
#pragma HLS INTERFACE mode=m_axi port=conv1_weights depth=N1*N0*F1*F1 bundle=conv1_weights offset=slave
#pragma HLS INTERFACE mode=m_axi port=conv1_biases depth=N1 bundle=conv1_weights
#pragma HLS INTERFACE mode=m_axi port=output_ftmap depth=N1*H*W bundle=output_ftmap offset=slave
#pragma HLS INTERFACE mode=s_axilite port=return

	static ftmap_t tiled_ouput[N1][TN1_O][TN1_O];
    static ftmap_t tiled_image_input[N0][TN1_I][TN1_I];

	static param_t localweight_conv[N1][N0][F1][F1];
	static param_t localbiase_conv[N1]={0};
#pragma HLS INTERFACE mode=ap_memory port=localweight_conv depth=N1*N0*H*W bundle=localweight_conv
#pragma HLS INTERFACE mode=ap_memory port=localbiase_conv depth=N1 bundle=localbiase_conv
	loading_weight1(conv1_weights,conv1_biases, localweight_conv,localbiase_conv);

	param_t temp_sum=0;
	const int padding=(F1/2);



    int tile_inh;
    int tile_inw;
#pragma HLS DATAFLOW

	Out_loop_H:
	for(int row=0;row<H;row+=TN1_O){

		Out_loop1_W:
		for(int col=0;col<W;col+=TN1_O){
			loading_Input1(tiled_image_input, input_ftmap,row,col,padding);
            memset(tiled_ouput,0,sizeof(tiled_ouput[0][0][0]*N1*TN1_O*TN1_O));
            tile_inh=0;
            tile_inw=0;    
            Out_loop_tile:
            for(int ti_f=0;ti_f<N1;ti_f++ ){

                Out_looptiled_H:
                for(int ti_j=0;ti_j<TN1_O;ti_j++){

                    out_looptiled_W:
                    for(int ti_k=0;ti_k<TN1_O;ti_k++){
                        temp_sum=0;

                        In_loop_til:
                        for(int ti_l=0;ti_l<N0;ti_l++ ){

                            kernel_loop_til:
                            for(int ke=0;ke<F1;ke++ ){
                                kernel_looptil:
                                for(int ken=0;ken<F1;ken++ ){
									#pragma HLS PIPELINE
                                    tile_inh=ti_j+ke;
                                    tile_inw=ti_k+ken;
        
                                    temp_sum+=localweight_conv[ti_f][ti_l][ke][ken]*tiled_image_input[ti_l][tile_inh][tile_inw];
                                }
                            }
                        }
                        temp_sum+=localbiase_conv[ti_f];
                        tiled_ouput[ti_f][ti_j][ti_k]=temp_sum >0 ? temp_sum :0;
                    }
                }
            }

            Storting_output1(output_ftmap,tiled_ouput,row,col);
		}
	}
			
}




