#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string.h>
#include <time.h>
#include <fstream>
using namespace std;

void gotoxy(int x,int y){
	HANDLE hCon;
	COORD dwPos;
	dwPos.X=x;
	dwPos.Y=y;
	hCon = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleCursorPosition(hCon,dwPos);
}
struct casas{
	char nombre_casa[30];
	float hipoteca;
	float cobro_casa;
	float precio_casa;
	int home = 0;
}propiedad;
struct carta{
	string letra;
	string letra2;
	string letra3;
}cartas;
int lista_avatar[9] = {241,157,158,206,207,241,156,64};
class jugadores{
	private:
		int x,y,personaje;
		char nombre[30];
		float dinero = 0;
		int dir_casas[10];
		int cant_cada[10];
		int cont_home;
		int tarjet_salida = 0;
		int cont_mov = 0;
		bool eliminado;
	public:
		jugadores(){
			
		}
		jugadores(int x,int y,int personaje,char nombre[30],float dinero){
			this->x = x;
			this->y = y;
			this->personaje =  personaje;
			strcpy(this->nombre,nombre);
			this->dinero = dinero;
		}
		~jugadores(){
			
		}
		void login_jugador(int x_a,int y_a,int personaje_l,char nombre_a[30]){
			this->x = x_a;
			this->y = y_a;
			this->personaje = personaje_l;
			strcpy(this->nombre,nombre_a);
			this->cont_mov = 0;
			this->cont_home = 0;
			this->dinero = 500;
			this->eliminado = false;
			this->tarjet_salida = 0;
		}
		void mostrar(){
			gotoxy(x,y);cout<<char(personaje);
		}
		int re_avat(){
			return personaje;
		}
		void mostrando_nombre(int v_x,int v_y){
			gotoxy(v_x,v_y);cout<<"EL GANDOR ES "<<nombre<<endl;
		}
		void nombre_a(){
			gotoxy(85,3);cout<<"TURNO DE : "<<nombre<<" :: "<<char(personaje);
			gotoxy(85,4);cout<<"DINERO : "<<dinero;
			gotoxy(85,5);cout<<"PROPIEDADES : ";
			gotoxy(85,6);cout<<"--> ";
			for(int i = 0;i < cont_home;i++){
				gotoxy(87 + (i*2),6);cout<<dir_casas[i]<<",";
			}
		}
		void get_tarjeta_salida(){
			this->tarjet_salida += 1;
		}
		void get_user_tarjet(){
			this->tarjet_salida -= 1;  
		}
		int set_vr_cant_tar(){
			return this->tarjet_salida;
		}
		void animacion_movimiento_lado(){
			x -= 7;
			gotoxy(x,y);cout<<char(personaje);
			Sleep(200);
			gotoxy(x + 7,y);cout<<" ";
		}
		void mov_isquierda(int valor){
			int aux = 0;
			//gotoxy(85,10);cout<<"x : "<<x<<"y: "<<y<<"cm : "<<cont_mov;
			for(int i = 0;i < valor;i++){
				gotoxy(90,10);cout<<"          ";
				gotoxy(85,11);cout<<"x : "<<x<<"y: "<<y<<"cm : "<<cont_mov;
				cont_mov += 1;
				gotoxy(x,y);cout<<" ";
				if(cont_mov == 36){
					cont_mov = 0;
				}else if(cont_mov > 28){
					y += 3;
				}else if(cont_mov > 18){
					x += 7;
				}else if(cont_mov > 10){ 
					y -= 3;
				}else{
					gotoxy(x,y);cout<<" ";
					if(cont_mov == 0){
						dinero += 200;
						gotoxy(85,18);cout<<"  RECIBISTE 200 "<<endl;
						this->dinero += 200;
						sleep(2);
						gotoxy(85,18);cout<<"                "<<endl;
					}
					x -= 7;
				}
				Sleep(200);
				gotoxy(x,y);cout<<char(personaje);
				//gotoxy(85,10);cout<<"x : "<<x<<"y: "<<y<<"cm : "<<cont_mov;
			}
		}
		void mov_derecha(int valor){
			
			this->x += (valor + 7);
		} 
		bool comp_nombre(char nom[30]){
			bool re = false;
			if(strcmp(nombre,nom)==0){
				re = true;
			}
			return re;
		}
		int v_pos_mov(){
			return cont_mov;
		}
		void get_home(int pos){
			this->dir_casas[cont_home] = pos;
			this->cant_cada[cont_home] += 1;
			cont_home += 1;
			this->dinero -= propiedad.precio_casa;
		}
		float set_dinero(){
			return dinero;
		}
		int precio_casa_pos(int posi){
			return this->cant_cada[posi];
		}
		int set_comparador_home(int valord){
			int val = cont_home + 1;
			for(int i = 0;i < cont_home;i++){
				if(valord == dir_casas[i]) val = i;
			}
			return val;
		}
		int set_precio_home(int posi){
			return cant_cada[posi];
		}
		void aumento_dinero(float dinero_a){
			this->dinero += dinero_a;
		}
		void decremento_dinero(float dinero_a){
			this->dinero -= dinero_a;
		}
		bool dato_eliminado(){
			return eliminado;
		}
		void eliminado_player(){
			this->eliminado = true;
			this->cont_home = 0;
			gotoxy(x,y);cout<<" ";
		}
		bool set_date_player(){
			return eliminado;
		}
		int get_cont_home(){
			return this->cont_home;
		}
		void set_aumento_home(){
			for(int i = i;i < cont_home;i++){
				if(dir_casas[i] == cont_mov){
					cant_cada[i] += 1;
				}
			}
		}
		void get_tarjeta_carcel(){
			if(tarjet_salida > 0){
				gotoxy(85,15);cout<<"POR LOS PELOS "<<endl;
				gotoxy(85,16);cout<<"SALISTE DE LA CARCEL "<<endl;
			}else{
				int aux = 0;
			//gotoxy(85,10);cout<<"x : "<<x<<"y: "<<y<<"cm : "<<cont_mov;
				for(int i = 0;i < 18;i++){
					gotoxy(90,10);cout<<"          ";
					gotoxy(85,11);cout<<"x : "<<x<<"y: "<<y<<"cm : "<<cont_mov;
					cont_mov += 1;
					gotoxy(x,y);cout<<" ";
					if(cont_mov == 37){
						cont_mov = 0;
					}else if(cont_mov > 28){
						y += 3;
					}else if(cont_mov > 18){
						x += 7;
					}else if(cont_mov > 10){ 
						y -= 3;
					}else{
						gotoxy(x,y);cout<<" ";
					}
					Sleep(200);
					gotoxy(x,y);cout<<char(personaje);
				}
			}
		}
		void get_avanse_go(){
			int aux = 0;
			//gotoxy(85,10);cout<<"x : "<<x<<"y: "<<y<<"cm : "<<cont_mov;
			for(int i = 0;i < 37;i++){
				gotoxy(90,10);cout<<"          ";
				gotoxy(85,11);cout<<"x : "<<x<<"y: "<<y<<"cm : "<<cont_mov;
				cont_mov += 1;
				gotoxy(x,y);cout<<" ";
				if(cont_mov == 37){
					cont_mov = 0;
				}else if(cont_mov > 28){
					y += 3;
				}else if(cont_mov > 18){
					x += 7;
				}else if(cont_mov > 10){ 
					y -= 3;
				}else{
					gotoxy(x,y);cout<<" ";
				}
				Sleep(200);
				gotoxy(x,y);cout<<char(personaje);
			}
		}
		void get_avanse_casu(int valor,bool active_v){
			do{
				gotoxy(90,10);cout<<"          ";
				gotoxy(85,11);cout<<"x : "<<x<<"y: "<<y<<"cm : "<<cont_mov;
				cont_mov += 1;
				gotoxy(x,y);cout<<" ";
				if(cont_mov == 37){
					cont_mov = 0;
				}else if(cont_mov > 28){
					y += 3;
				}else if(cont_mov > 18){
					x += 7;
				}else if(cont_mov > 10){ 
					y -= 3;
				}else{
					if(active_v){
						if(cont_mov == 0){
							dinero += 200;
							gotoxy(85,18);cout<<"  RECIBISTE 200 "<<endl;
							this->dinero += 200;
							sleep(2);
							gotoxy(85,18);cout<<"                "<<endl;
						}
					}
					gotoxy(x,y);cout<<" ";
				}
				Sleep(200);
				gotoxy(x,y);cout<<char(personaje);
			}while(cont_mov != valor);
		}
		void datos_guardado(int dat){
			ofstream datos;
			if(dat == 1){
				datos.open("datos//1.txt",ios::out);
			}else if(dat == 2){
				datos.open("datos//2.txt",ios::out);
			}else if(dat == 3){
				datos.open("datos//3.txt",ios::out);
			}else if(dat == 4){
				datos.open("datos//4.txt",ios::out);
			}else if(dat == 5){
				datos.open("datos//5.txt",ios::out);
			}
			datos<<nombre<<" "<<personaje<<" "<<x<<" "<<y<<" "<<cont_mov<<" "<<dinero<<" "<<eliminado<<" "<<cont_home<<" "<<tarjet_salida;
			datos.close();
		}
};

void table_d(){
	for(int i = 3,r = 10;i < 81;i++){
		if(i == 3){
			gotoxy(i,0);printf("%C",201);
			gotoxy(i,3);printf("%C",204);		
		}else if(i == 80){
			gotoxy(i,0);printf("%C",187);
		}else if(i == r){
			gotoxy(i,0);printf("%C",203);
			gotoxy(i,3);printf("%C",202);
			r += 7;
		}else{
			gotoxy(i,0);printf("%C",205);
			gotoxy(i,3);printf("%C",205);
		}
	}
	for(int i = 3,r = 10;i < 81;i++){
		if(i == r){
			gotoxy(i,1);printf("%C",186);
			gotoxy(i,2);printf("%C",186);
			gotoxy(i,25);printf("%C",186);
			gotoxy(i,26);printf("%C",186);
			r += 7;
		}
	}
	for(int i = 3,r = 10;i < 81;i++){
		if(i == 3){
			gotoxy(i,24);printf("%C",204);
			gotoxy(i,27);printf("%C",200);
		}else if(i == 80){
			gotoxy(i,27);printf("%C",188);
		}else if(i == r){
			gotoxy(i,24);printf("%C",203);
			gotoxy(i,27);printf("%C",202);
			r+=7;
		}else{
			gotoxy(i,24);printf("%C",205);
			gotoxy(i,27);printf("%C",205);
		}
	}
	//bordes laterales externos I I
	for(int i = 1,r = 3;i < 27;i++){
		if(i == r){
			gotoxy(3,i);printf("%C",204);
			gotoxy(80,i);printf("%C",185);
			r += 3; 
		}else{
			gotoxy(3,i);printf("%C",186);
			gotoxy(80,i);printf("%C",186);
		}
	}
	//internas 
	for(int i = 4,r = 6;i < 24;i++){
		if(i == r){
			gotoxy(10,i);printf("%C",186);
			gotoxy(73,i);printf("%C",204);
			gotoxy(10,i);printf("%C",185);
			r += 3;
		}else{
			gotoxy(10,i);printf("%C",186);
			gotoxy(73,i);printf("%C",186);
		}
	}
	for(int i = 6;i < 24;i += 3){
		for(int r = 4;r < 10;r++){
			gotoxy(r,i);printf("%C",205);
			gotoxy(70 +r,+i);printf("%C",205);
			
		}
	}
	gotoxy(73,3);printf("%C",206);
	gotoxy(10,3);printf("%C",206);
	gotoxy(10,24);printf("%C",206);
	gotoxy(73,24);printf("%C",206);
}
void dando_va(){
	for(int i = 77,r = 1;i > 5;i-= 7){
		if(i==21){
			gotoxy(i,25);cout<<"A";
			gotoxy(i,26);cout<<"C";
		}else if(i==42){
			gotoxy(i,25);cout<<"F";
			gotoxy(i,26);cout<<"S";
		}else if(i == 77){
			gotoxy(i,25);cout<<"G";
			gotoxy(i,26);cout<<"O";
		}else if(i==56){
			gotoxy(i,25);cout<<"C";
			gotoxy(i,26);cout<<"D";
		}else{
			gotoxy(i,26);cout<<r;
			r++;
		}
	}
	for(int i = 5,r = 21;i < 24;i += 3){
		if(i==14){
			gotoxy(76,i);cout<<"F";
			gotoxy(77,i);cout<<"E";
		}else{
			gotoxy(76,i);cout<<r;
			r--;
		}
	}
	for(int i = 5,r = 14;i < 24;i += 3){
		if(i==14){
			gotoxy(6,i);cout<<"F";
			gotoxy(7,i);cout<<"O";
		}else{
			gotoxy(6,i);cout<<r;
			r--;
		}
	}
	for(int i = 6,r = 15;i < 77;i += 7){
		if(i == 6){
			gotoxy(i,1);cout<<"v";
			gotoxy(i,2);cout<<"C";
		}else if(i==20){
			gotoxy(i,1);cout<<"A";
			gotoxy(i,2);cout<<"C";
		}else if(i==41){
			gotoxy(i,1);cout<<"F";
			gotoxy(i,2);cout<<"N";
		}else if(i == 62){
			gotoxy(i,1);cout<<"C";
			gotoxy(i,2);cout<<"D";
		}else if(i==57){
			gotoxy(i,1);cout<<"C";
			gotoxy(i,2);cout<<"D";
		}else{
			gotoxy(i,2);cout<<r;
			r++;
		}
	}
	for(int i = 5,r = 22;i < 24;i += 3){
		if(i==14){
			gotoxy(76,i);cout<<"F";
			gotoxy(77,i);cout<<"E";
		}else{
			gotoxy(76,i);cout<<r;
			r++;
		}
	}
}
void titulo(){
	gotoxy(55,0);cout<<"MONOPOLY";
	for(int i = 0;i < 20;i++){
		gotoxy(48 + i,1);cout<<char(238);
	}cout<<endl;
}

void figura_mono(){
	gotoxy(18,4);cout<<"    @@@*@@@@@@@@@@           @@@@@   ";
	gotoxy(18,5);cout<<"     @@ /@@@@@@@@@(          @@@@@#  ";
	gotoxy(18,6);cout<<"      @@ /@@@@@@@@@(          @@@@@#   ";
	gotoxy(18,7);cout<<"       .@@@( @@@@@@@         @@@@@@@%     @@@@";
	gotoxy(18,8);cout<<"        * * &@@@@@@@@@@@@@@@@@@%,.*&@@@@@@@";
	gotoxy(18,9);cout<<"      /@@@,     @@@@@@/                (  ";
	gotoxy(18,10);cout<<"   @@@    @@@@@(                       @@ ";
	gotoxy(18,11);cout<<"  @@   @@@@      @#  @@@        @@  @   @@";
	gotoxy(18,12);cout<<" @@  @@@@          @@@*           @@@    @%";
	gotoxy(18,13);cout<<" @@  @@@  &.       @@@/           @@@     @ @@ ";
	gotoxy(18,14);cout<<"  @@    ,@                    @           @@ ,@ ";
	gotoxy(18,15);cout<<"  @#      @         (@@#  , @@@@  #@@*    @@%  @ ";
	gotoxy(18,16);cout<<"   @@@@@.    @@@@@#                    %@@@@@@/";
	gotoxy(18,17);cout<<"       @@    @@            @@@@            @@ ";
	gotoxy(18,18);cout<<"         @@     @@@@%&@@@   &&   @@@%(&@@@ ";
	gotoxy(18,19);cout<<"              &@@@               @@@  ";
	gotoxy(18,20);cout<<"                   .@@@@@@@@@@& ";
	gotoxy(18,21);cout<<"                    @@    (    @@  ";
	gotoxy(18,22);cout<<"                    @@&@@(  @@@@@";
}
void dibujo_dado(int valor){
	int dibu = 42;
	gotoxy(90,8);cout<<"                 ";
	gotoxy(90,9);cout<<"                 ";
	if(valor == 1){
		gotoxy(90,8);cout<<char(dibu);
	}else if(valor == 2){
		gotoxy(90,8);cout<<char(dibu)<<"  "<<char(dibu);
	}else if(valor == 3){
		gotoxy(90,8);cout<<char(dibu)<<"  "<<char(dibu)<<"  "<<char(dibu);
	}else if(valor == 4){
		gotoxy(90,8);cout<<char(dibu)<<"  "<<char(dibu)<<"  "<<char(dibu);
		gotoxy(90,9);cout<<char(dibu);
	}else if(valor == 5){
		gotoxy(90,8);cout<<char(dibu)<<"  "<<char(dibu)<<"  "<<char(dibu);
		gotoxy(90,9);cout<<char(dibu)<<"  "<<char(dibu);
	}else if(valor == 6){
		gotoxy(90,8);cout<<char(dibu)<<"  "<<char(dibu)<<"  "<<char(dibu);
		gotoxy(90,9);cout<<char(dibu)<<"  "<<char(dibu)<<"  "<<char(dibu);
	}
}
int val_dado(){
	int valor=0;
	srand(time(NULL));
	gotoxy(52,19);cout<<" DADO ";
	for(int i = 0;i < 4;i++){
		for(int r = 1;r < 6;r++){
			//gotoxy(54,20);cout<<1 + rand()%(6);
			dibujo_dado(1 + rand()%(6));
			Sleep(150);
		}
	}
	valor = 1 + rand()%(6);
	dibujo_dado(valor);
	gotoxy(54,20);cout<<valor;
	return valor;
}

void efecto_teclado(char texto[],int figura){
	string letra,letra2;
	int x = 50,y = 10;
	for(int i = 0 ; i < strlen(texto);i++){
		gotoxy(x + i + 3, y);cout<<" ";
		gotoxy(x-2,y);cout<<" ";
		letra += texto[i];
		if(i%3==0){
			x -= 1;
		}else if(x == 20){
			y += 1;
			x = 50; 
			letra = " ";
		}
		gotoxy(x-2,y);cout<<char(figura);
		gotoxy(x,y);cout<<letra <<" "<<char(figura);
		Sleep(50);
	}
}
void efecto_borrado(){
	for(int i = 9;i < 13;i++){
		for(int r = 15;r < 110;r++){
			gotoxy(r,i);cout<<" ";
			Sleep(40);
		}
	}
}
void teqled_enter(){
	char letra[] ="BIENVENIDO A MI JUEGO , AHORA UNAS INSTRUCCIONES ANTES DE COMENZAR EL JUEGO , LOS RECURSOS DE ESTA PARTIDA SON LIMITADOS , YA SEA EL DINERO O LAS PROPIEDADES , EL ULTIMO JUGADOR EN TENER PROPIEDADES Y DINERO  GANA , AHORA BUENA SUERTE  JUGADOR ";
	efecto_teclado(letra,186);
	efecto_borrado();
}