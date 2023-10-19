#include "srcnn.h"
#include <algorithm>
// implements conv3 layer of SRCNN
void conv3(ftmap_t input_ftmap[N2][H][W],
           param_t conv3_weights[N3][N2][F3][F3],
           param_t conv3_biases[N3],
           ftmap_t output_ftmap[N3][H][W])
{
    // implement conv3 layer of SRCNN here
	param_t accum=0;
	param_t curren_bias=0;
	param_t temp_sum=0;
	const int padding=(F3/2);

	int inh;
	int inw;
	int tem_inh;
	int tem_inw;
	Out_lopp:
	for(int i=0;i<N3;i++ ){

		Out_loop1:
		for(int j=0;j<H;j++){

			out_loop2:
			for(int k=0;k<W;k++){
				temp_sum=0;

				in_loop2:
				for(int l=0;l<N2;l++ ){


					for(int ke=0;ke<F3;ke++ ){

						for(int ken=0;ken<F3;ken++ ){
							inh=j+ke;
							inw=k+ken;
							tem_inh=std::max(std::min(inh-padding,H-1) ,0);
							tem_inw=std::max(std::min(inw-padding,W-1) ,0);
							temp_sum+=conv3_weights[i][l][ke][ken]*input_ftmap[l][tem_inh][tem_inw];
						}

					}

				}
				temp_sum+=conv3_biases[i];
				output_ftmap[i][j][k]=temp_sum ;
			}

		}


	}
}
