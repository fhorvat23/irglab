#include "Shader.h"
#include "FPSManager.h"
#include "TriangleObject.h"
#include "TriangleMesh.h"
#include "Renderer.h"
#include "MyGLM.h"
#include "InputManager.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>	

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <assimp/Importer.hpp>      
#include <assimp/scene.h>           
#include <assimp/postprocess.h> 

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <cstdio>
#include <cstdlib>

#include <iostream>

int width = 700, height = 500;

Shader* loadShader(char* path, char* naziv, char* geom_naziv) {
	std::string sPath(path);
	std::string pathVert;
	std::string pathFrag;
	std::string pathGeom;

	pathVert.append(path, sPath.find_last_of("\\/") + 1);
	pathFrag.append(path, sPath.find_last_of("\\/") + 1);
	pathGeom.append(path, sPath.find_last_of("\\/") + 1);
	if (pathFrag[pathFrag.size() - 1] == '/') {
		pathVert.append("shaders/");
		pathFrag.append("shaders/");
		pathGeom.append("shader/");
	}
	else if (pathFrag[pathFrag.size() - 1] == '\\') {
		pathVert.append("shaders\\");
		pathFrag.append("shaders\\");
		pathGeom.append("shaders\\");
	}
	else {
		std::cerr << "nepoznat format pozicije shadera";
		exit(1);
	}

	pathVert.append(naziv);
	pathVert.append(".vert");
	pathFrag.append(naziv);
	pathFrag.append(".frag");
	pathGeom.append(geom_naziv);
	pathGeom.append(".geom");

	if (strcmp(geom_naziv, "None") == 0)
		return new Shader(pathVert.c_str(), pathFrag.c_str(), nullptr);
	else
		return new Shader(pathVert.c_str(), pathFrag.c_str(), pathGeom.c_str());
}

int main(int argc, char* argv[]) {
	std::cout << argv[0] << std::endl;

	GLFWwindow* window;

	glfwInit();
	gladLoadGL();

	//glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	//glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	//glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	//glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);

	window = glfwCreateWindow(width, height, "Zadatak 6", nullptr, nullptr);
	if (window == nullptr) {
		fprintf(stderr, "Failed to Create OpenGL Context");
		exit(EXIT_FAILURE);
	}
	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		fprintf(stderr, "Failed to initialize GLAD");
		exit(-1);
	}
	fprintf(stderr, "OpenGL %s\n", glGetString(GL_VERSION));

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	//glEnable(GL_CULL_FACE); //ukljuci uklanjanje straznjih poligona -- za ovaj primjer je iskljuceno
	//glCullFace(GL_BACK); 

	//glClearColor(0.15, 0.1, 0.1, 1); //boja brisanja platna izmedu iscrtavanja dva okvira
	//glClearColor(0.8, 0.75, 0.75, 1);
	glClearColor(0.75, 0.75, 0.75, 1);

	glfwSwapInterval(0); //ne cekaj nakon iscrtavanja (vsync)

	FPSManager FPSManagerObject(window, 60, 1.0, "Zadatak 6");

	Shader* shader1 = loadShader(argv[0], "shader1", "shader1");
	Shader* shader2 = loadShader(argv[0], "shader1", "shader2");
	Shader* shader3 = loadShader(argv[0], "shader3", "shader3");
	Shader* shader_ax = loadShader(argv[0], "shader3", "None");

	Assimp::Importer importer;

	std::string path(argv[0]);
	std::string dirPath(path, 0, path.find_last_of("\\/"));
	std::string resPath(dirPath);
	resPath.append("\\resources");
	std::string objPath(resPath);
	objPath.append("\\glava\\glava.obj");
	//objPath.append("\\kocka\\kocka.obj");
	//objPath.append("\\teddy\\teddy.obj");

	const aiScene* scene = importer.ReadFile(objPath.c_str(),
		aiProcess_CalcTangentSpace |
		aiProcess_Triangulate |
		aiProcess_JoinIdenticalVertices |
		aiProcess_SortByPType |
		aiProcess_FlipUVs |
		aiProcess_GenNormals
	);

	if (!scene) {
		std::cerr << importer.GetErrorString();
		return false;
	}

	aiMesh* mesh = scene->mMeshes[0];

	std::vector<Renderable*> renderables;
	std::vector<glm::vec3> verts, norms, uvCoords;
	std::vector<unsigned int> indices;
	glm::vec3 vert, norm, uvcoord;
	for (int i = 0; i < mesh->mNumVertices; i++) {
		vert = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);
		//norm = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
		//uvcoord = glm::vec3(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y, mesh->mTextureCoords[0][i].z);
	
		verts.push_back(vert);
		norms.push_back(norm);
		uvCoords.push_back(uvcoord);
	}
	for (int i = 0; i < mesh->mNumFaces; i++) {
		for (int j = 0; j < mesh->mFaces[i].mNumIndices; j++)
			indices.push_back(mesh->mFaces[i].mIndices[j]);
	}

	TriangleMesh* rend = new TriangleMesh(verts, norms, uvCoords, indices);
	rend->normalize();
	renderables.push_back(rend);

	std::vector<Object*> objects;

	TriangleObject* obj1 = new TriangleObject(shader1, renderables, glm::vec3(0.0f, 0.0f, 0.0f),
		glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	obj1->setPosition(glm::vec3(1.0f, 0.0f, 1.0f));
	obj1->rotate(glm::rotate(glm::mat4(1), glm::radians(30.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
	//obj1->globalMove(glm::vec3(1.0f, 0.0f, 0.0f));
	//obj1->localMove(glm::vec3(0.0f, 0.0f, 1.0f));
	//obj1->rotate(glm::rotate(glm::mat4(1), glm::radians(30.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
	//obj1->localMove(glm::vec3(0.0f, 0.0f, 1.0f));
	objects.push_back(obj1);

	TriangleObject* obj2 = new TriangleObject(shader1, renderables, glm::vec3(0.0f, 0.0f, 0.0f),
		glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	obj2->setPosition(glm::vec3(0.2f, 2.0f, -4.2f));
	obj2->rotate(glm::rotate(glm::mat4(1), glm::radians(-21.85f), glm::vec3(0.0f, 1.0f, 0.0f)));
	objects.push_back(obj2);

	Renderer renderer(objects, width, height);

	InputManager::init(&renderer, &renderer.camera, true, width, height);

	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	glfwSetFramebufferSizeCallback(window, InputManager::framebuffer_size_callback);
	glfwSetCursorPosCallback(window, InputManager::cursor_position_callback);
	glfwSetKeyCallback(window, InputManager::key_callback);
	glfwSetScrollCallback(window, InputManager::scroll_callback);
	glfwSetMouseButtonCallback(window, InputManager::mouse_button_callback);

	while (glfwWindowShouldClose(window) == false) {

		//shader1->setUniform("time", (float)glfwGetTime());

		float deltaTime = (float)FPSManagerObject.enforceFPS(false);
		renderer.update(deltaTime);

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		renderer.drawWorldAxis(shader_ax, shader2);
		//renderer.render(shader1, shader_ax);
		renderer.render(shader2, shader_ax);
		//renderer.render(shader3, shader_ax);

		glfwSwapBuffers(window);
		InputManager::poll_events();

		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
			glfwSetWindowShouldClose(window, true);

	}

	delete shader1;
	delete shader2;
	delete shader3;
	delete shader_ax;
	delete obj1;
	delete obj2;
	delete rend;
	renderer.deleteBuffers();

	glfwTerminate();

	return EXIT_SUCCESS;
}