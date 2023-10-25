#include "srcnn.h"


void loading_weight2(param_t conv2_weights[N2][N1][F2][F2],param_t conv2_biases[N2],param_t localweight2_conv[N2][N1][F2][F2],param_t localbiase2_conv[N2])
{
	for(int fe=0;fe<N2;fe++){
		for(int fen=0;fen<N1;fen++){

			for(int h=0;h<F2;h++){
                
				memcpy(&localweight2_conv[fe][fen][h][0],(const param_t*) &conv2_weights[fe][fen][h],sizeof(param_t)*F2 );
			}
		}
	}
    memcpy(localbiase2_conv,(const param_t *)&conv2_biases[0],sizeof(param_t)*N2 );
}
void loading_weight3(param_t conv3_weights[N3][N2][F3][F3],param_t conv3_biases[N3],param_t localweight3_conv[N3][N2][F3][F3],param_t localbiase3_conv[N3])
{
	for(int fe=0;fe<N3;fe++){
		for(int fen=0;fen<N2;fen++){
			for(int h=0;h<F3;h++){
				memcpy(&localweight3_conv[fe][fen][h][0],(const param_t*) &conv3_weights[fe][fen][h],sizeof(param_t)*F3 );

			}
		}
	}
    memcpy(localbiase3_conv,(const param_t *)&conv3_biases[0],sizeof(param_t)*N3 );
}
void Storting_output3(ftmap_t output_ftmap[N3][H][W],ftmap_t tiled_output3[N3][TN1_O][TN1_O],int ROW,int COL)
{
    //TN is tiling size
	for(int fe=0;fe<N3;fe++){
        for(int h=0;h<TN1_O;h++){
            memcpy(&output_ftmap[fe][ROW+h][COL],&tiled_output3[fe][h],TN1_O*sizeof(ftmap_t) );
        }
	}
}



void loading_Input3(ftmap_t tiled_image_input2[N2][TN3_I][TN3_I],ftmap_t input_ftmap[N1][H][W],param_t localweight2_conv[N2][N1][F2][F2],param_t localbiase2_conv[N2],int row, int col, int padding )
{
    int tem_inh;
    int tem_inw;

    param_t temp_sum=0;

    for (int fea=0; fea<N2;fea++){
        for( int i=0; i<TN3_I;i++){
            for( int j=0; j<TN3_I;j++){
                temp_sum=0;
                for (int ti_l=0;ti_l<N1;ti_l++ ){
                    
                    tem_inh=std::max(std::min(row-padding+i,H-1) ,0);
                    tem_inw=std::max(std::min(col-padding+j,W-1) ,0);
                    temp_sum+=input_ftmap[ti_l][tem_inh][tem_inw]*localweight2_conv[fea][ti_l][0][0];
                }
                temp_sum+=localbiase2_conv[fea];
                tiled_image_input2[fea][i][j]=temp_sum >0 ? temp_sum :0;
            }
        }
    }
    
}

// implements conv1 layer of SRCNN
void conv23_tiled_m(ftmap_t input_ftmap[N1][H][W],
           param_t conv2_weights[N2][N1][F2][F2],
           param_t conv2_biases[N2],
           param_t conv3_weights[N3][N2][F3][F3],
           param_t conv3_biases[N3],
           ftmap_t output_ftmap[N3][H][W])
{
#pragma HLS INTERFACE mode=m_axi port=input_ftmap depth=N1*H*W bundle=input_ftmap offset=slave
#pragma HLS INTERFACE mode=m_axi port=conv2_weights depth=N2*N1*F2*F2 bundle=conv2_weights offset=slave
#pragma HLS INTERFACE mode=m_axi port=conv2_biases depth=N2 bundle=conv2_weights
#pragma HLS INTERFACE mode=m_axi port=conv3_weights depth=N3*N2*F3*F3 bundle=conv3_weights offset=slave
#pragma HLS INTERFACE mode=m_axi port=conv3_biases depth=N3 bundle=conv3_weights
#pragma HLS INTERFACE mode=m_axi port=output_ftmap depth=N3*H*W bundle=output_ftmap offset=slave
#pragma HLS INTERFACE mode=s_axilite port=return

	static ftmap_t tiled_output3[N3][TN1_O][TN1_O];
    //static ftmap_t output2[N2][H][W];
    //static ftmap_t tiled_image_input1[N2][TN3_I][TN3_I];
    static ftmap_t tiled_image_input2[N2][TN3_I][TN3_I];

	static param_t localweight2_conv[N2][N1][F2][F2];
	static param_t localbiase2_conv[N2]={0};
    static param_t localweight3_conv[N3][N2][F3][F3];
	static param_t localbiase3_conv[N3]={0};
#pragma HLS INTERFACE mode=ap_memory port=localweight2_conv depth=N2*N1*F2*F2 bundle=localweight2_conv
#pragma HLS INTERFACE mode=ap_memory port=localbiase2_conv depth=N2 bundle=localbiase2_conv
#pragma HLS INTERFACE mode=ap_memory port=localweight3_conv depth=N3*N2*F3*F3 bundle=localweight3_conv
#pragma HLS INTERFACE mode=ap_memory port=localbiase3_conv depth=N3 bundle=localbiase3_conv
	loading_weight2(conv2_weights,conv2_biases, localweight2_conv,localbiase2_conv);
    loading_weight3(conv3_weights,conv3_biases, localweight3_conv,localbiase3_conv);

	param_t temp_sum=0;
    param_t temp_sum3=0;
    const int padding2=0;
	const int padding3=(F3/2);



    int tile_inh;
    int tile_inw;
   // Out_loop2_H:
    // for(int row=0;row<H;row+=TN1_O){

    //     Out_loop2_W:
    //     for(int col=0;col<W;col+=TN1_O){
    //         loading_Input2(tiled_image_input1, input_ftmap,row,col,padding2);

    //         Out_loop2_tile:
    //         for(int ti_f=0;ti_f<N2;ti_f++ ){

    //             Out_loop2tiled_H:
    //             for(int ti_j=0;ti_j<TN2_I;ti_j++){

    //                 out_loop2tiled_W:
    //                 for(int ti_k=0;ti_k<TN2_I;ti_k++){
    //                     temp_sum=0;

    //                     In_loop2_til:
    //                     for(int ti_l=0;ti_l<N1;ti_l++ ){
    //                         #pragma HLS PIPELINE off

    //                         temp_sum+=localweight2_conv[ti_f][ti_l][0][0]*tiled_image_input1[ti_l][ti_j][ti_k];
    //                     }
    //                     temp_sum+=localbiase2_conv[ti_f];
    //                     output2[ti_f][row+ti_j][col+ti_k]=temp_sum >0 ? temp_sum :0;
    //                 }

    //             }

    //         }

    //     }

    // }




	Out_loop23_H:
	for(int row=0;row<H;row+=TN1_O){

		Out_loop23_W:
		for(int col=0;col<W;col+=TN1_O){
			loading_Input3(tiled_image_input2, input_ftmap,localweight2_conv,localbiase2_conv,row,col,padding3);
            //memset(tiled_output2,0,sizeof(tiled_output2[0][0][0]*N2*TN1_O*TN1_O));
            memset(tiled_output3,0,sizeof(tiled_output3[0][0][0]*N3*TN1_O*TN1_O));
            tile_inh=0;
            tile_inw=0;    
            Out_loop33_tile: 
            for(int ti_f3=0;ti_f3<N3;ti_f3++ ){

                Out_loop33tiled_H:
                for(int ti_j3=0;ti_j3<TN1_O;ti_j3++){

                    out_loop33tiled_W:
                    for(int ti_k3=0;ti_k3<TN1_O;ti_k3++){
                        temp_sum3=0;

                        In_loop33_til:
                        for(int ti_l3=0;ti_l3<N2;ti_l3++ ){

                            kernel_loop33_til:
                            for(int ke3=0;ke3<F3;ke3++ ){
                                kernel_loop33til:
                                for(int ken3=0;ken3<F3;ken3++ ){
                        
                                    #pragma HLS PIPELINE off
                                    tile_inh=ti_j3+ke3;
                                    tile_inw=ti_k3+ken3;
                                    temp_sum3+=localweight3_conv[ti_f3][ti_l3][ke3][ken3]* tiled_image_input2[ti_l3][tile_inh][tile_inw];
                                    
                                }
                            }
                        }
                        temp_sum3+=localbiase3_conv[ti_f3];
                        tiled_output3[ti_f3][ti_j3][ti_k3]=temp_sum3;
                    }
                }
            }

            Storting_output3(output_ftmap,tiled_output3,row,col);
		}
	}
			
}




