// Local Headers
#include "Shader.h"
#include "FPSManager.h"
//#include "DataModel.h"

// System Headers
#include <glad/glad.h>
#include <GLFW/glfw3.h>	

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


// Standard Headers
#include <cstdio>
#include <cstdlib>

#include <iostream>

//int width = 500, height = 500;

enum color {
	RED = 0, 
	GREEN = 1,
	BLUE = 2
};

class DrawModel {

};

class DataModel {
public:
	color selected_color = RED;
	int width, height;
	GLint lok_uniform_mat = 0;
	GLint lok_uniform_color = 0;
	GLint lok_uniform_bool = 0;
	GLint lok_uniform_time = 0;
	glm::vec3 trenutna_boja;
	std::vector<float> vrhovi;
	std::vector<float> boje_vrhova;
	std::vector<unsigned int> indeksi;
	bool new_data = false;

	DataModel(int width, int height);
	void setUniformVar(Shader* sjencar);
	void changeColorSelection(color col);
	void changeColor(bool plus);
};

DataModel data_model = DataModel(1000, 1000);

//malo je nespretno napravljeno jer ne koristimo c++17, a treba podrzati i windows i linux,
//slobodno pozivajte new Shader(...); direktno
Shader* loadShader(char* path, char* naziv) {
	std::string sPath(path);
	std::string pathVert;
	std::string pathFrag;

	pathVert.append(path, sPath.find_last_of("\\/") + 1);
	pathFrag.append(path, sPath.find_last_of("\\/") + 1);
	if (pathFrag[pathFrag.size() - 1] == '/') {
		pathVert.append("shaders/");
		pathFrag.append("shaders/");
	}
	else if (pathFrag[pathFrag.size() - 1] == '\\') {
		pathVert.append("shaders\\");
		pathFrag.append("shaders\\");
	}
	else {
		std::cerr << "nepoznat format pozicije shadera";
		exit(1);
	}

	pathVert.append(naziv);
	pathVert.append(".vert");
	pathFrag.append(naziv);
	pathFrag.append(".frag");

	return new Shader(pathVert.c_str(), pathFrag.c_str());
}

//funkcija koja se poziva prilikom mijenjanja velicine prozora, moramo ju povezati pomocu glfwSetFramebufferSizeCallback
void framebuffer_size_callback(GLFWwindow * window, int Width, int Height)
{
	data_model.width = Width;
	data_model.height = Height;

	glViewport(0, 0, Width, Height);

}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (key == GLFW_KEY_R && action == GLFW_PRESS)
		data_model.changeColorSelection(color::RED);
	else if (key == GLFW_KEY_G && action == GLFW_PRESS)
		data_model.changeColorSelection(color::GREEN);
	else if (key == GLFW_KEY_B && action == GLFW_PRESS)
		data_model.changeColorSelection(color::BLUE);

	if (key == GLFW_KEY_EQUAL && (action == GLFW_PRESS || action == GLFW_REPEAT))
		data_model.changeColor(true);
	if (key == GLFW_KEY_MINUS && (action == GLFW_PRESS || action == GLFW_REPEAT))
		data_model.changeColor(false);
}

void scroll_callback(GLFWwindow* window, double oxffset, double yoffset) {
	if (yoffset > 0)
		data_model.changeColor(true);
	else
		data_model.changeColor(false);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
		double xpos, ypos;
		glfwGetCursorPos(window, &xpos, &ypos);
		//std::vector<float> p { static_cast<float>(xpos), static_cast<float>(ypos), 0 };
		//data_model.vrhovi.insert(data_model.vrhovi.end(), p.begin(), p.end());
		data_model.vrhovi.insert(data_model.vrhovi.end(), { float(xpos), float(ypos), 0 });
		glm::vec3 boja = data_model.trenutna_boja;
		data_model.boje_vrhova.insert(data_model.boje_vrhova.end(), { boja.x, boja.y, boja.z });
		data_model.new_data = true;

		unsigned int n = data_model.vrhovi.size()/3;
		std::cout << n << std::endl;
		if (n >= 3) {
			data_model.indeksi.insert(data_model.indeksi.end(), { n - 3, n - 2, n - 1 });

			for (int i = 0; i < data_model.vrhovi.size(); i++) {
				if (i % 3 == 0) std::cout << std::endl;
				std::cout << data_model.vrhovi[i] << " ";
			}
			std::cout << std::endl;
		}
	}
}
  
DataModel::DataModel(int width, int height) : width(width), height(height) {
	trenutna_boja = { 1, 0, 0 };
}

void DataModel::setUniformVar(Shader* sjencar) {
	lok_uniform_mat = glGetUniformLocation(sjencar->ID, "tMatrica");
	lok_uniform_color = glGetUniformLocation(sjencar->ID, "u_color");
	lok_uniform_bool = glGetUniformLocation(sjencar->ID, "use_uniform");
	lok_uniform_time = glGetUniformLocation(sjencar->ID, "u_time");
}

void DataModel::changeColorSelection(color col) {
	selected_color = col;
}

void DataModel::changeColor(bool plus) {
	if (plus)
		trenutna_boja[selected_color] = std::min(1.f, trenutna_boja[selected_color] + (float)0.05);
	else
		trenutna_boja[selected_color] = std::max(0.f, trenutna_boja[selected_color] - (float)0.05);
}

int main(int argc, char * argv[]) {
	std::cout << argv[0] << std::endl;
	/*********************************************************************************************/
	//postavljanje OpenGL konteksta, dohvacanje dostupnih OpenGL naredbi
	GLFWwindow* window;

	glfwInit();
	gladLoadGL();

	//glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	//glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	//glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	//glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);


	window = glfwCreateWindow(data_model.width, data_model.height, "Zadatak X", nullptr, nullptr);
	// provjeri je li se uspio napraviti prozor
	if (window == nullptr) {
		fprintf(stderr, "Failed to Create OpenGL Context");
		exit(EXIT_FAILURE);
	}
	glfwMakeContextCurrent(window);

	// dohvati sve dostupne OpenGL funkcije
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		fprintf(stderr, "Failed to initialize GLAD");
		exit(-1);
	}
	fprintf(stderr, "OpenGL %s\n", glGetString(GL_VERSION));


	//glEnable(GL_DEPTH_TEST); //ukljuci z spremnik (prikazuju se oni fragmenti koji su najblizi promatracu)
	//glDepthFunc(GL_LESS);
		
	//glEnable(GL_CULL_FACE); //ukljuci uklanjanje straznjih poligona -- za ovaj primjer je iskljuceno
	//glCullFace(GL_BACK); 

	//glClearColor(0.15, 0.1, 0.1, 1); //boja brisanja platna izmedu iscrtavanja dva okvira
	glClearColor(0.8, 0.75, 0.75, 1);

	glfwSwapInterval(0); //ne cekaj nakon iscrtavanja (vsync)

	FPSManager FPSManagerObject(window, 60, 1.0, "Zadatak X");

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback); //funkcija koja se poziva prilikom mijenjanja velicine prozora
	glfwSetKeyCallback(window, key_callback);
	glfwSetScrollCallback(window, scroll_callback);
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	
	
	/*********************************************************************************************/
	//indeksirani vrhovi i boje u odvojenim poljima. Konkretni podaci

	//svaki redak je jedna koordinata (x, y, z)
	float indeksiraniVrhovi[18] = {
			-1,  -1, 0,
			 1,  -1, 0,
			 0,   1, 0,
			-0.4, -0.1, 0,
			 0.4, -0.1, 0,
			 0,  -0.9, 0
	};

	//svaki redak je jedna boja vezana uz vrh na istoj poziciji kao u prethodnom polju (r, g, b)
	float indeksiraneBoje[18] = {
		1, 0, 0,
		0, 1, 0,
		0, 0, 1,
		0, 1, 1,
		1, 0, 1,
		1, 1, 0
	};

	//svaki redak je jedan trokut
	/*unsigned int indeksi[12] = {
		0, 5, 3,
		3, 5, 4,
		5, 1, 4,
		3, 4, 2
	};*/

	//kvadratic koji prikazuje boju
	//float kvadraticBoje[18] = {
	//	-1, -1, 0,
	//	 1, -1, 0,
	//	-1,  1, 0,
	//	 1, -1, 0,
	//	 1,  1, 0,
	//	-1,  1, 0
	//};
	float kvadraticBoje[18] = {
		10, 50, 0,
		50, 50, 0,
		10, 10, 0,
		50, 50, 0,
		50, 10, 0,
		10, 10, 0
	};


	//ucitavanje sjencara i dohvat uniform varijable

	Shader *sjencar = loadShader(argv[0], "shader");
	//GLint lokacijaUniformVarijable = glGetUniformLocation(sjencar->ID, "tMatrica");
	data_model.setUniformVar(sjencar);

	/*********************************************************************************************/
	//prenosenje podataka i objasnjavanje u kojem formatu su ti podaci
	//generiranje buffera
	//GLuint VAO;
	//GLuint VBO[2];
	//GLuint EBO;

	//glGenVertexArrays(1, &VAO);
	//glGenBuffers(2, VBO);
	//glGenBuffers(1, &EBO);

	//glBindVertexArray(VAO);
	//	//buffer za koordinate i povezi s nultim mjestom u sjencaru -- layout (location = 0)
	//	glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
	//	glBufferData(GL_ARRAY_BUFFER, sizeof(indeksiraniVrhovi), indeksiraniVrhovi, GL_STATIC_DRAW);
	//	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	//	
	//	//buffer za boje i povezi s prvim mjestom u sjencaru -- layout (location = 1)
	//	glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
	//	glBufferData(GL_ARRAY_BUFFER, sizeof(indeksiraneBoje), indeksiraneBoje, GL_STATIC_DRAW);
	//	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

	//	glEnableVertexAttribArray(0);
	//	glEnableVertexAttribArray(1);

	//	//buffer za indekse, moze biti samo jedan GL_ELEMENT_ARRAY_BUFFER po VAO
	//	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	//	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indeksi), (void*)(&indeksi[0]), GL_STATIC_DRAW);
	//glBindVertexArray(0);

	GLuint VAO[3];
	GLuint VBO[4];
	GLuint EBO;

	glGenVertexArrays(3, VAO);
	glGenBuffers(4, VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO[0]);
		glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
		glBufferData(GL_ARRAY_BUFFER, sizeof(kvadraticBoje), kvadraticBoje, GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

		glEnableVertexAttribArray(0);
	glBindVertexArray(0);

	glBindVertexArray(VAO[1]);
		glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
		glBufferData(GL_ARRAY_BUFFER, data_model.vrhovi.size() * sizeof(float), data_model.vrhovi.data(), GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

		glBindBuffer(GL_ARRAY_BUFFER, VBO[2]);
		glBufferData(GL_ARRAY_BUFFER, data_model.boje_vrhova.size() * sizeof(float), data_model.boje_vrhova.data(), GL_STATIC_DRAW);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

		glEnableVertexAttribArray(0);
		glEnableVertexAttribArray(1);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, data_model.indeksi.size() * sizeof(unsigned int), data_model.indeksi.data(), GL_STATIC_DRAW);
	glBindVertexArray(0);

	glBindVertexArray(VAO[2]);
		glBindBuffer(GL_ARRAY_BUFFER, VBO[3]);
		glBufferData(GL_ARRAY_BUFFER, data_model.vrhovi.size() * sizeof(float), data_model.vrhovi.data(), GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

		glEnableVertexAttribArray(0);
	glBindVertexArray(0);

	std::cout << VAO[0] << " " << VBO[0] << std::endl;

	glm::mat4 proj = glm::ortho(0.0f, (float)data_model.width, (float)data_model.height, 0.0f);

	/*********************************************************************************************/
	//glavna petlja za prikaz
	while (glfwWindowShouldClose(window) == false) {

		float deltaTime = (float)FPSManagerObject.enforceFPS(false);

		/****************************/

		//pobrisi platno
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		/****************************/
		//iscrtavanje
		//za svaku instancu objekta saljemo naredbu za iscrtavanje. podaci o modelu ostaju na grafickoj, mijenja se samo uniform varijabla.
		glUseProgram(sjencar->ID);

		glUniformMatrix4fv(data_model.lok_uniform_mat, 1, GL_FALSE, &proj[0][0]);

		glUniform3f(data_model.lok_uniform_color, data_model.trenutna_boja[0], data_model.trenutna_boja[1], data_model.trenutna_boja[2]);
		glUniform1i(data_model.lok_uniform_bool, true);
		//glViewport(10, data_model.height - 10 - 40, 40, 40);

		glBindVertexArray(VAO[0]);
		glDrawArrays(GL_TRIANGLES, 0, 6);
		glBindVertexArray(0);

		glUniform1i(data_model.lok_uniform_bool, false);
		if (data_model.vrhovi.size() / 3 >= 3) {

			//glViewport(0, 0, data_model.width, data_model.height);

			float time = glfwGetTime();
			glUniform1f(data_model.lok_uniform_time, time);

			glBindVertexArray(VAO[1]);

			if (data_model.new_data) {
				
				glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
				glBufferData(GL_ARRAY_BUFFER, (data_model.vrhovi.size()+3) * sizeof(float), data_model.vrhovi.data(), GL_DYNAMIC_DRAW);

				glBindBuffer(GL_ARRAY_BUFFER, VBO[2]);
				glBufferData(GL_ARRAY_BUFFER, (data_model.boje_vrhova.size()+3) * sizeof(float), data_model.boje_vrhova.data(), GL_DYNAMIC_DRAW);

				glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
				glBufferData(GL_ELEMENT_ARRAY_BUFFER, (data_model.indeksi.size()+3) * sizeof(unsigned int), data_model.indeksi.data(), GL_DYNAMIC_DRAW);

				glBindBuffer(GL_ARRAY_BUFFER, VBO[3]);
				glBufferData(GL_ARRAY_BUFFER, data_model.vrhovi.size() * sizeof(float), data_model.vrhovi.data(), GL_DYNAMIC_DRAW);
				
				data_model.new_data = false;
			}

			glDrawElements(GL_TRIANGLES, data_model.indeksi.size(), GL_UNSIGNED_INT, 0);

			double xpos, ypos;
			glfwGetCursorPos(window, &xpos, &ypos);
			float curr_pos[3] = { (float)xpos, (float)ypos, 0.f };
			float curr_color[3] = { data_model.trenutna_boja.x, data_model.trenutna_boja.y, data_model.trenutna_boja.z };
			unsigned int n = data_model.vrhovi.size() / 3;
			unsigned int curr_idx[3] = { n - 2, n - 1, n };

			glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
			glBufferSubData(GL_ARRAY_BUFFER, data_model.vrhovi.size() * sizeof(float), 3 * sizeof(float), curr_pos);

			glBindBuffer(GL_ARRAY_BUFFER, VBO[2]);
			glBufferSubData(GL_ARRAY_BUFFER, data_model.boje_vrhova.size() * sizeof(float), 3 * sizeof(float), curr_color);

			glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
			glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, data_model.indeksi.size() * sizeof(unsigned int), 3 * sizeof(unsigned int), curr_idx);

			n = data_model.indeksi.size() * sizeof(unsigned int);
			glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, (void*) n);

			glBindVertexArray(0);
			
			glUniform3f(data_model.lok_uniform_color, 0.f, 0.f, 0.f);
			glUniform1i(data_model.lok_uniform_bool, true);
			glLineWidth(5);

			glBindVertexArray(VAO[2]);
			glDrawArrays(GL_LINE_STRIP, 0, data_model.vrhovi.size()/3);
			glBindVertexArray(0);
		}


		glfwSwapBuffers(window);
		glfwPollEvents();

		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
			glfwSetWindowShouldClose(window, true);

	}   
		
	delete sjencar;
	glDeleteBuffers(3, VBO);
	glDeleteBuffers(1, &EBO);
	//glDeleteVertexArrays(1, &VAO);
	glDeleteVertexArrays(2, VAO);

	glfwTerminate();

    return EXIT_SUCCESS;
}
