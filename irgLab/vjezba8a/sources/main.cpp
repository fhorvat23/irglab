#include "Shader.h"
#include "FPSManager.h"
#include "TriangleObject.h"
#include "TriangleMesh.h"
#include "BezierCurve.h"
#include "Curve.h"
#include "BezierBuilder.h"
#include "Material.h"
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

int width = 1200, height = 800;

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

	window = glfwCreateWindow(width, height, "Zadatak 8a", nullptr, nullptr);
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
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);

	//glEnable(GL_CULL_FACE); //ukljuci uklanjanje straznjih poligona -- za ovaj primjer je iskljuceno
	//glCullFace(GL_BACK); 

	//glClearColor(0.15, 0.1, 0.1, 1); //boja brisanja platna izmedu iscrtavanja dva okvira
	//glClearColor(0.8, 0.75, 0.75, 1);
	glClearColor(0.75, 0.75, 0.75, 1);

	glfwSwapInterval(0); //ne cekaj nakon iscrtavanja (vsync)

	FPSManager FPSManagerObject(window, 60, 1.0, "Zadatak 8a");

	Shader* shader = loadShader(argv[0], "shader", "shader");
	Shader* shader_no_geom = loadShader(argv[0], "shader0", "None");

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

	glm::vec3 ambientColor;
	aiColor3D ambientK, diffuseK, specularK, reflectiveK, emissiveK;
	float shininessK;
	if (scene->HasMaterials()) {
		aiString naziv;

		std::cout << "naziv: ";
		scene->mMaterials[1]->Get(AI_MATKEY_NAME, naziv);
		std::cout << naziv.C_Str() << std::endl;

		std::cout << "pozicija teksture: ";

		aiString texturePosition;
		int width, height, nrChannels;
		unsigned char* data;
		if (AI_SUCCESS == scene->mMaterials[1]->Get(AI_MATKEY_TEXTURE(aiTextureType_DIFFUSE, 0), texturePosition)) {
			std::cout << texturePosition.C_Str() << std::endl;
			std::string texPath(resPath);

			texPath.append("\\glava\\");
			texPath.append(texturePosition.C_Str());

			//stbi_set_flip_vertically_on_load(true); //flipana y koordinata kod robota, obavezno provjeriti
			data = stbi_load(texPath.c_str(), &width, &height, &nrChannels, 0);
			stbi_image_free(data); //brisanje na kraju
		}

		std::cout << "ambient: ";
		scene->mMaterials[1]->Get(AI_MATKEY_COLOR_AMBIENT, ambientK);
		std::cout << ambientK.r << " " << ambientK.g << " " << ambientK.b << std::endl;

		std::cout << "diffuse: ";
		scene->mMaterials[1]->Get(AI_MATKEY_COLOR_DIFFUSE, diffuseK);
		std::cout << diffuseK.r << " " << diffuseK.g << " " << diffuseK.b << std::endl;

		std::cout << "specular: ";
		scene->mMaterials[1]->Get(AI_MATKEY_COLOR_SPECULAR, specularK);
		std::cout << specularK.r << " " << specularK.g << " " << specularK.b << std::endl;

		std::cout << "shininess ";
		scene->mMaterials[1]->Get(AI_MATKEY_SHININESS, shininessK);
		std::cout << shininessK << std::endl;

		// emissive komponenta se ne trazi za implementirati u lab. vježbama
		std::cout << "emissive: ";
		scene->mMaterials[1]->Get(AI_MATKEY_COLOR_EMISSIVE, emissiveK);
		std::cout << emissiveK.r << " " << emissiveK.g << " " << emissiveK.b << std::endl;

		std::cout << "- - - - - - - - - - - - -" << std::endl;
		std::cout << "____________________________________________________" << std::endl;

	}

	Material head_material(glm::vec3(ambientK.r, ambientK.g, ambientK.b),
						   glm::vec3(diffuseK.r, diffuseK.g, diffuseK.b),
		                   glm::vec3(specularK.r, specularK.g, specularK.b),
		                   shininessK);

	Light light(glm::vec3(8, 8, 8),
				glm::vec3(1, 1, 1),
				glm::vec3(0.0, 2.0, 1.0));

	TriangleMesh* rend = new TriangleMesh(verts, norms, uvCoords, indices);
	rend->normalize();
	renderables.push_back(rend);

	std::vector<Object*> objects;

	TriangleObject* obj1 = new TriangleObject(shader, renderables, glm::vec3(0.0f, 0.0f, 0.0f),
		glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f), head_material);
	obj1->setPosition(glm::vec3(3.0f, 2.0f, -3.0f));
	obj1->rotate(glm::rotate(glm::mat4(1), glm::radians(30.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
	//obj1->globalMove(glm::vec3(1.0f, 0.0f, 0.0f));
	//obj1->localMove(glm::vec3(0.0f, 0.0f, 1.0f));
	//obj1->rotate(glm::rotate(glm::mat4(1), glm::radians(30.0f), glm::vec3(0.0f, 1.0f, 0.0f)));
	//obj1->localMove(glm::vec3(0.0f, 0.0f, 1.0f));
	objects.push_back(obj1);

	TriangleObject* obj2 = new TriangleObject(shader, renderables, glm::vec3(0.0f, 0.0f, 0.0f),
		glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f), head_material);
	obj2->setPosition(glm::vec3(0.2f, 2.0f, -4.2f));
	obj2->rotate(glm::rotate(glm::mat4(1), glm::radians(-21.85f), glm::vec3(0.0f, 1.0f, 0.0f)));
	objects.push_back(obj2);

	BezierBuilder bezier_builder = BezierBuilder(500);
	std::vector<glm::vec3> points{
		glm::vec3(0.0, 0.0, 1.0),
		glm::vec3(2.0, 0.0, 0.0),
		glm::vec3(0.0, 2.0, 0.0),
		glm::vec3(0.0, 0.0, -1.0)
	};

	renderables.clear();
	Curve* a_curve = bezier_builder.makeApproximationCurve(points);
	renderables.push_back(a_curve);
	BezierCurve* approx_curve = new BezierCurve(shader_no_geom, renderables, a_curve->getPos(), head_material);
	objects.push_back(approx_curve);

	renderables.clear();
	Curve* i_curve = bezier_builder.makeInterpolationCurve(points);
	renderables.push_back(i_curve);
	BezierCurve* interpol_curve = new BezierCurve(shader_no_geom, renderables, i_curve->getPos(), head_material);
	objects.push_back(interpol_curve);

	renderables.clear();
	Curve* poly = bezier_builder.getControlPolygon(points);
	renderables.push_back(poly);
	BezierCurve* polygon = new BezierCurve(shader_no_geom, renderables, poly->getPos(), head_material);
	objects.push_back(polygon);

	renderables.clear();
	std::vector<glm::vec3> control_points;
	BezierCurve* dynamic_approx = new BezierCurve(shader_no_geom, renderables, glm::vec3(0, 0, 0), head_material);
	BezierCurve* dynamic_interpol = new BezierCurve(shader_no_geom, renderables, glm::vec3(0, 0, 0), head_material);
	BezierCurve* dynamic_polygon = new BezierCurve(shader_no_geom, renderables, glm::vec3(0, 0, 0), head_material);
	objects.push_back(dynamic_approx);
	objects.push_back(dynamic_interpol);
	objects.push_back(dynamic_polygon);

	int animation_step = 0;
	float t = 0.0f;
	float speed = 2.0f;
	Curve* animation_curve;
	std::vector<glm::vec3> animation_points;

	Renderer renderer(objects, width, height, light);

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

		if (InputManager::new_control_point) {
			control_points.push_back(renderer.camera.position);
			if (control_points.size() >= 4) {
				renderer.unregisterRenderable(dynamic_approx);
				renderer.unregisterRenderable(dynamic_interpol);
				renderer.unregisterRenderable(dynamic_polygon);
				delete dynamic_approx;
				delete dynamic_interpol;
				delete dynamic_polygon;

				std::vector<glm::vec3> last4(control_points.end() - 4, control_points.end());
				dynamic_approx = new BezierCurve(shader_no_geom, std::vector<Renderable*>{bezier_builder.makeApproximationCurve(control_points)}, glm::vec3(0, 0, 0), head_material);
				dynamic_interpol = new BezierCurve(shader_no_geom, std::vector<Renderable*>{bezier_builder.makeInterpolationCurve(last4)}, glm::vec3(0, 0, 0), head_material);
				dynamic_polygon = new BezierCurve(shader_no_geom, std::vector<Renderable*>{bezier_builder.getControlPolygon(control_points)}, glm::vec3(0, 0, 0), head_material);

				renderer.registerRenderable(dynamic_approx);
				renderer.registerRenderable(dynamic_interpol);
				renderer.registerRenderable(dynamic_polygon);

				animation_curve = bezier_builder.makeApproximationCurve(control_points);
				animation_points = animation_curve->getVertices();
			}
			InputManager::new_control_point = false;
		}

		if (InputManager::animate && control_points.size() >= 4) {
			glm::vec3 a = animation_points[animation_step];
			glm::vec3 b = animation_points[animation_step + 1];

			glm::vec3 direction = b - a;
			float length = glm::length(direction);

			t += speed * deltaTime / length;
			glm::vec3 position;
			position = glm::mix(a, b, t);
			if (animation_step == animation_points.size() - 1) position = animation_points.back();

			if (t >= 1.0f) {
				t -= 1.0f;
				animation_step++;

				if (animation_step == animation_points.size() - 1) {
					InputManager::animate = false;
					animation_step = 0;
				}
			}
			renderer.camera.setPosition(position);
			renderer.camera.setOrientation(glm::vec3(0.0f, 0.0, 0.0), glm::vec3(0.0f));
			//renderer.camera.setOrientation(renderer.camera.position+direction, glm::vec3(0.0, 0.0, 0.0));
		}

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		//renderer.moveObject(obj1, glm::vec3(0.01, 0.0, 0.0));
		renderer.drawWorldAxis(shader_no_geom, shader);
		//renderer.render(shader1, shader_ax);
		renderer.render(shader, shader_no_geom);
		//renderer.render(shader3, shader_ax);

		glfwSwapBuffers(window);
		InputManager::poll_events();

		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
			glfwSetWindowShouldClose(window, true);

	}

	delete shader;
	delete shader_no_geom;
	delete obj1;
	delete obj2;
	delete rend;
	renderer.deleteBuffers();

	glfwTerminate();

	return EXIT_SUCCESS;
}