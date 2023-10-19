#include "srcnn.h"
#include <algorithm>
// implements conv1 layer of SRCNN
void conv1(ftmap_t input_ftmap[N0][H][W],
           param_t conv1_weights[N1][N0][F1][F1],
           param_t conv1_biases[N1],
           ftmap_t output_ftmap[N1][H][W])
{
    // implement conv1 layer of SRCNN here
	param_t accum=0;
	param_t curren_bias=0;
	param_t temp_sum=0;
	const int padding=(F1/2);

	int inh;
	int inw;
	int tem_inh;
	int tem_inw;
	Out_lopp:
	for(int i=0;i<N1;i++ ){

		Out_loop1:
		for(int j=0;j<H;j++){

			out_loop2:
			for(int k=0;k<W;k++){
				temp_sum=0;

				in_loop2:
				for(int l=0;l<N0;l++ ){


					for(int ke=0;ke<F1;ke++ ){

						for(int ken=0;ken<F1;ken++ ){
							inh=j+ke;
							inw=k+ken;
							tem_inh=std::max(std::min(inh-padding,H-1) ,0);
							tem_inw=std::max(std::min(inw-padding,W-1) ,0);
							temp_sum+=conv1_weights[i][l][ke][ken]*input_ftmap[l][tem_inh][tem_inw];
						}

					}

				}
				temp_sum+=conv1_biases[i];
				output_ftmap[i][j][k]=temp_sum >0 ? temp_sum :0;
			}
//			output_ftmap[i][h][w]=temp_sum;

		}


	}
}
