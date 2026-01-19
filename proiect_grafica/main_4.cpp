//// Codul sursa este adaptat dupa OpenGLBook.com
//
//#include <windows.h>  // biblioteci care urmeaza sa fie incluse
//#include <stdlib.h> // necesare pentru citirea shader-elor
//#include <stdio.h>
//#include <GL/glew.h> // glew apare inainte de freeglut
//#include <GL/freeglut.h> // nu trebuie uitat freeglut.h
//#include "loadShaders.h"
//
//#include <glm/glm.hpp>
//#include "glm/gtc/matrix_transform.hpp"
//#include "glm/gtx/transform.hpp"
//#include "glm/gtc/type_ptr.hpp"
//
//#include <vector>
//#include <stack>
//
////////////////////////////////////////
//
//GLuint
//	GroundVaoId,
//	GroundVboId,
//	GroundEboId;
//
//GLuint
//	SphereVaoId,
//	SphereVboId,
//	SphereEboId;
//
//GLuint
//	viewLocation,
//	projLocation,
//	codColLocation,
//	obsLocation,
//	modelMatrixLocation,
//	ProgramId;
//
//glm::mat4
//	view, projection;
//
//bool RENDER_POINTS = false;
//bool RENDER_TRIANGLES = false;
//
//const int grid_size = 100; // Dimensiunea chunk-ului de pamant randat
//const float step = 10.f; // Distantele dintre varfuri adiacente
//const int NR_VERT_GROUND = grid_size * grid_size; // Numarul total de varfuri din chunk
//const int NR_IND_GROUND = (grid_size - 1) * (grid_size - 1) * 6; // Numarul de indici necesari pentru a desena triunghiurile solului. 
//
//const float hill_height = 170.f;
//const float hill_spread = 100.0f;
//
//GLfloat groundVertices[NR_VERT_GROUND * 4]; // Bufferul pentru varfuri. * 4 din cauza coordonatelor x y z w
//GLfloat groundColors[NR_VERT_GROUND * 4];   // Bufferul pentru culori. * 4 din cauza r g b a
//GLuint groundIndices[NR_IND_GROUND];		// Bufferul pentru indici.
//GLfloat groundNormals[NR_VERT_GROUND * 3];  // Bufferul pentru normale;
//
//std::vector<GLfloat> sphereVertices;
//std::vector<GLuint> sphereIndices;
//int sphereIndexCount = 0;
//
//// Valoarea lui pi;
//float const PI = 3.141592;
////	Elemente pentru matricea de vizualizare;
//float refX = 0.0f, refY = 0.0f, refZ = 0.0f,
//obsX, obsY, obsZ,
//vX = 0.0f, vY = 0.0f, vZ = 1.0f;
////	Elemente pentru deplasarea pe sfera;
//float alpha = 0.5f, beta = 0.0f, dist = 500.0f,
//incrAlpha1 = 0.01, incrAlpha2 = 0.01;
////	Elemente pentru matricea de proiectie;
//float
//winWidth = 800, winHeight = 600,
//dNear = 10.f, fov = 90.f * PI / 180;
//
//// Variabile furnica
//glm::vec3 antPos = glm::vec3(20.0f, 20.0f, 0.0f); // Pozitia initiala
//float antHeading = 0.0f;                          // Directia (0 = Est, PI/2 = Nord etc.)
//float antSpeed = 2.0f;                            // Cat de repede merge la o apasare
//float antSize = 2.5f;
//float antLegOffset = antSize;
//
//struct Material {
//	glm::vec3 ambient, diffuse, specular, emission;
//	GLfloat shininessValue;
//};
//
//struct LightSource {
//	glm::vec4 position;
//	glm::vec3 ambient, diffuse, specular, attenuation;
//};
//
//// Variabile globale pentru control
//Material groundMat;
//LightSource mainLight;
//
//// Actualizarea proprietatilor materialului;
//void updateMaterial(Material mat) {
//	glUniform3fv(glGetUniformLocation(ProgramId, "materialShader.emission"), 1, glm::value_ptr(mat.emission));
//	glUniform3fv(glGetUniformLocation(ProgramId, "materialShader.ambient"), 1, glm::value_ptr(mat.ambient));
//	glUniform3fv(glGetUniformLocation(ProgramId, "materialShader.diffuse"), 1, glm::value_ptr(mat.diffuse));
//	glUniform3fv(glGetUniformLocation(ProgramId, "materialShader.specular"), 1, glm::value_ptr(mat.specular));
//	glUniform1f(glGetUniformLocation(ProgramId, "materialShader.shininessValue"), mat.shininessValue);
//}
//
//void updateLight(LightSource light) {
//	glUniform4fv(glGetUniformLocation(ProgramId, "lightShader.position"), 1, glm::value_ptr(light.position));
//	glUniform3fv(glGetUniformLocation(ProgramId, "lightShader.ambient"), 1, glm::value_ptr(light.ambient));
//	glUniform3fv(glGetUniformLocation(ProgramId, "lightShader.diffuse"), 1, glm::value_ptr(light.diffuse));
//	glUniform3fv(glGetUniformLocation(ProgramId, "lightShader.specular"), 1, glm::value_ptr(light.specular));
//	glUniform3fv(glGetUniformLocation(ProgramId, "lightShader.attenuation"), 1, glm::value_ptr(light.attenuation));
//}
//
//void GenerateSphereData(float radius, int rings, int sectors) {
//	sphereVertices.clear();
//	sphereIndices.clear();
//
//	float const R = 1.0f / (float)(rings - 1);
//	float const S = 1.0f / (float)(sectors - 1);
//
//	for (int r = 0; r < rings; ++r) {
//		for (int s = 0; s < sectors; ++s) {
//			float const y = sin(-PI / 2 + PI * r * R);
//			float const x = cos(2 * PI * s * S) * sin(PI * r * R);
//			float const z = sin(2 * PI * s * S) * sin(PI * r * R);
//
//			// Coordonate pozitie (x,y,z,w) - Layout 0
//			sphereVertices.push_back(x * radius);
//			sphereVertices.push_back(y * radius);
//			sphereVertices.push_back(z * radius);
//			sphereVertices.push_back(1.0f);
//
//			// Culoare (nefolosita momentan, dar structura o cere) - Layout 1
//			sphereVertices.push_back(0.0f); sphereVertices.push_back(0.0f); sphereVertices.push_back(0.0f); sphereVertices.push_back(1.0f);
//
//			// Normale (nx,ny,nz) - Layout 2 (Pentru o sfera centrata in origine, normala e identica cu pozitia normalizata)
//			sphereVertices.push_back(x);
//			sphereVertices.push_back(y);
//			sphereVertices.push_back(z);
//		}
//	}
//
//	for (int r = 0; r < rings - 1; ++r) {
//		for (int s = 0; s < sectors - 1; ++s) {
//			sphereIndices.push_back(r * sectors + s);
//			sphereIndices.push_back(r * sectors + (s + 1));
//			sphereIndices.push_back((r + 1) * sectors + s);
//			sphereIndices.push_back((r + 1) * sectors + s);
//			sphereIndices.push_back(r * sectors + (s + 1));
//			sphereIndices.push_back((r + 1) * sectors + (s + 1));
//		}
//	}
//	sphereIndexCount = sphereIndices.size();
//}
//
//void ProcessNormalKeys(unsigned char key, int x, int y)
//{
//	float lightStep = 10.f;
//
//	switch (key) {
//		case 'w': mainLight.position.y += lightStep; break; // Înainte
//		case 's': mainLight.position.y -= lightStep; break; // Înapoi
//		case 'a': mainLight.position.x -= lightStep; break; // Stânga
//		case 'd': mainLight.position.x += lightStep; break; // Dreapta
//
//		case 'i':
//			antPos.y += antSpeed;       // Mergem in Nord (+Y)
//			antHeading = PI / 2.0f;     // Ne rotim cu fata spre Nord (90 grade)
//			break;
//		case 'k':
//			antPos.y -= antSpeed;       // Mergem in Sud (-Y)
//			antHeading = -PI / 2.0f;    // Ne rotim spre Sud (-90 grade)
//			break;
//		case 'j':
//			antPos.x -= antSpeed;       // Mergem in Vest (-X)
//			antHeading = PI;            // Ne rotim spre Vest (180 grade)
//			break;
//		case 'l':
//			antPos.x += antSpeed;       // Mergem in Est (+X)
//			antHeading = 0.0f;          // Ne rotim spre Est (0 grade)
//			break;
//
//		case '+':
//			dist -= 5.0;	//	Apasarea tastelor `+` si `-` schimba pozitia observatorului (se apropie / departeaza);
//			break;
//		case '-':
//			dist += 5.0;
//			break;
//
//		case 'p': RENDER_POINTS = !RENDER_POINTS; break;
//		case 't': RENDER_TRIANGLES = !RENDER_TRIANGLES; break;
//		case 'r': mainLight.position = glm::vec4(0.0f, 0.0f, 300.0f, 1.0f); break;
//	}
//	if (key == 27)
//		exit(0);
//}
//
//void ProcessSpecialKeys(int key, int xx, int yy)
//{
//	switch (key)				//	Procesarea tastelor 'LEFT', 'RIGHT', 'UP', 'DOWN';
//	{							//	duce la deplasarea observatorului pe suprafata sferica in jurul cubului;
//		case GLUT_KEY_LEFT:
//			beta -= 0.05;
//			break;
//		case GLUT_KEY_RIGHT:
//			beta += 0.05;
//			break;
//		case GLUT_KEY_UP:
//			alpha += incrAlpha1;
//			if (abs(alpha - PI / 2) < 0.05) {
//				incrAlpha1 = 0.f;
//			} else {
//				incrAlpha1 = 0.01f;
//			}
//			break;
//		case GLUT_KEY_DOWN:
//			alpha -= incrAlpha2;
//			if (abs(alpha + PI / 2) < 0.05) {
//				incrAlpha2 = 0.f;
//			} else {
//				incrAlpha2 = 0.01f;
//			}
//			break;
//		case GLUT_KEY_F1:
//			mainLight.diffuse.r = (float)rand() / (float)RAND_MAX;
//			mainLight.diffuse.g = (float)rand() / (float)RAND_MAX;
//			mainLight.diffuse.b = (float)rand() / (float)RAND_MAX;
//
//			mainLight.specular = mainLight.diffuse;
//			break;
//	}
//}
//
//void ReshapeFunction(GLint newWidth, GLint newHeight)
//{
//	glViewport(0, 0, newWidth, newHeight);
//	winWidth = newWidth;
//	winHeight = newHeight;
//	winWidth = winWidth / 10, winHeight = winHeight / 10;
//}
//
//float GetNoise(float x, float y) {
//	float n = 0;
//
//	// Stratul 1: Forme mari de relief (dealuri secundare pe musuroi)
//	// Frecventa mica (0.01), Amplitudine mare (15.0 - 20.0)
//	n += 10.0f * sin(x * 0.012f + y * 0.011f);
//
//	// Stratul 2: Denivelari medii
//	n += 5.0f * cos(x * 0.025f - y * 0.021f);
//
//	// Stratul 3: Detalii la limita vizibilitatii (frecventa maxima permisa de step=10)
//	// n-ar trebui sa depaseasca 0.04-0.05
//	n += 4.f * sin(x * 0.045f + y * 0.038f);
//
//	// Stratul 4: Micro-variatii (doar pentru a "murdari" putin normalele)
//	n += 3.f * sin(x * 0.05f) * cos(y * 0.05f);
//
//	return n;
//}
//
//float GetHeight(float x, float y) {
//	float distSq = x * x + y * y;
//
//	// Termenul Gaussian: a * exp( - (dist^2) / (2 * sigma^2) )
//	float gaussian = hill_height * exp(-distSq / (2.0f * hill_spread * hill_spread));
//
//	float noise = GetNoise(x,y);
//
//	return gaussian + noise;
//}
//
//float GetHeight2(float x, float y) {
//	float distSq = x * x + y * y;
//
//	// 1. Musuroiul (Gaussiana pozitiva)
//	float hill = hill_height * exp(-distSq / (2.0f * hill_spread * hill_spread));
//
//	// 2. Gaura (Gaussiana negativa)
//	// Parametri: 
//	// - hole_depth: cat de adanca e gaura (ex: 40.0f)
//	// - hole_width: cat de larga e deschiderea (ex: 20.0f)
//	float hole_depth = 50.0f;
//	float hole_width = 15.0f;
//	float hole = hole_depth * exp(-distSq / (2.0f * hole_width * hole_width));
//
//	// 3. Zgomotul de relief
//	float noise = GetNoise(x, y);
//
//	// Rezultatul: Musuroiul MINUS Gaura PLUS Zgomotul
//	return (hill - hole) + noise;
//}
//
//glm::vec3 GetNormal(float x, float y) {
//	float delta = step * 0.01f; // O deplasare mica pentru calculul pantei
//
//	// 1. Calculam inaltimile in punctele vecine
//	float z_left = GetHeight(x - delta, y);
//	float z_right = GetHeight(x + delta, y);
//	float z_down = GetHeight(x, y - delta);
//	float z_up = GetHeight(x, y + delta);
//
//	// 2. Calculam pantele (derivatele parțiale)
//	float dz_dx = (z_right - z_left) / (2.0f * delta);
//	float dz_dy = (z_up - z_down) / (2.0f * delta);
//
//	glm::vec3 norm = glm::normalize(glm::vec3(-dz_dx, -dz_dy, 1.0f));
//
//	return norm;
//}
//
//void CreateGroundVBO(void) {
//	// Generarea coordonatelor pentru varfuri, impreuna cu culorile varfurilor
//	for (int i = 0; i < grid_size; ++i) {
//		for (int j = 0; j < grid_size; ++j) {
//			int index = i * grid_size + j;
//
//			float x = (j - grid_size / 2.0f) * step;
//			float y = (i - grid_size / 2.0f) * step;
//			float z = GetHeight(x, y);
//
//			glm::vec3 normal = GetNormal(x, y);
//			groundNormals[index * 3 + 0] = normal.x;
//			groundNormals[index * 3 + 1] = normal.y;
//			groundNormals[index * 3 + 2] = normal.z;
//
//			groundVertices[index * 4 + 0] = x;
//			groundVertices[index * 4 + 1] = y;
//			groundVertices[index * 4 + 2] = z;
//			groundVertices[index * 4 + 3] = 1.f;
//
//			//float h_factor = z / 60.0f;
//			//groundColors[index * 4 + 0] = 0.4f + 0.15f * h_factor;
//			//groundColors[index * 4 + 1] = 0.25f + 0.1f * h_factor;
//			
//			// rgb01(0.69, 0.467, 0.047)
//			// rgb01(0.5, 0.35, 0.1)
//
//			groundColors[index * 4 + 0] = 0.82f;
//			groundColors[index * 4 + 1] = 0.6f;
//			groundColors[index * 4 + 2] = 0.26f;
//			groundColors[index * 4 + 3] = 1.0f;
//		}
//	}
//
//	// Generarea indicilor pentru triunghiuri
//	int current = 0;
//
//	for (int i = 0; i < grid_size - 1; ++i) {
//		for (int j = 0; j < grid_size - 1; ++j) {
//			int row1 = i * grid_size;
//			int row2 = (i + 1) * grid_size;
//
//			groundIndices[current++] = row1 + j;
//			groundIndices[current++] = row1 + j + 1;
//			groundIndices[current++] = row2 + j;
//			groundIndices[current++] = row1 + j + 1;
//			groundIndices[current++] = row2 + j + 1;
//			groundIndices[current++] = row2 + j;
//		}
//	}
//
//	// VAO
//	glGenVertexArrays(1, &GroundVaoId);
//	glBindVertexArray(GroundVaoId);
//
//	// VBO
//	glGenBuffers(1, &GroundVboId);
//	glBindBuffer(GL_ARRAY_BUFFER, GroundVboId);
//
//	// Alocam spatiu pentru ambele arrayuri de varfuri si culori in acelasi vbo
//	glBufferData(GL_ARRAY_BUFFER, sizeof(groundVertices) + sizeof(groundColors) + sizeof(groundNormals), NULL, GL_STATIC_DRAW);
//	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(groundVertices), groundVertices);
//	glBufferSubData(GL_ARRAY_BUFFER, sizeof(groundVertices), sizeof(groundColors), groundColors);
//	glBufferSubData(GL_ARRAY_BUFFER, sizeof(groundVertices) + sizeof(groundColors), sizeof(groundNormals), groundNormals);
//
//	// EBO
//	glGenBuffers(1, &GroundEboId);
//	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, GroundEboId);
//	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(groundIndices), groundIndices, GL_STATIC_DRAW);
//
//	// Atribut 0 = Coordonate
//	glEnableVertexAttribArray(0);
//	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 0, NULL);
//
//	// Atribut 1 = Culoare
//	glEnableVertexAttribArray(1);
//	glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)sizeof(groundVertices));
//
//	// Atribut 2 = Normalele la suprafata
//	glEnableVertexAttribArray(2);
//	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, (const GLvoid*)(sizeof(groundVertices) + sizeof(groundColors)));
//}
//
//void CreateSphereVBO() {
//	GenerateSphereData(1.0f, 20, 20);
//
//	glGenVertexArrays(1, &SphereVaoId);
//	glBindVertexArray(SphereVaoId);
//
//	glGenBuffers(1, &SphereVboId);
//	glBindBuffer(GL_ARRAY_BUFFER, SphereVboId);
//	glBufferData(GL_ARRAY_BUFFER, sphereVertices.size() * sizeof(GLfloat), &sphereVertices[0], GL_STATIC_DRAW);
//
//	glGenBuffers(1, &SphereEboId);
//	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, SphereEboId);
//	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sphereIndices.size() * sizeof(GLuint), &sphereIndices[0], GL_STATIC_DRAW);
//
//	// Calculam stride-ul (cat ocupa un vertex complet: 4 poz + 4 col + 3 norm = 11 float-uri)
//	GLsizei stride = (4 + 4 + 3) * sizeof(GLfloat);
//
//	// Atribut 0: Pozitie
//	glEnableVertexAttribArray(0);
//	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, stride, (void*)0);
//
//	// Atribut 1: Culoare
//	glEnableVertexAttribArray(1);
//	glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride, (void*)(4 * sizeof(GLfloat)));
//
//	// Atribut 2: Normala
//	glEnableVertexAttribArray(2);
//	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(8 * sizeof(GLfloat)));
//}
//
//void DrawAnt(glm::vec3 pos, float heading, float ant_size = 2.5f) {
//	Material antMat;
//	antMat.emission = glm::vec3(0.0f);
//	antMat.ambient = glm::vec3(0.1f, 0.1f, 0.1f);
//	antMat.diffuse = glm::vec3(0.2f, 0.15f, 0.1f);
//	antMat.specular = glm::vec3(0.6f);
//	antMat.shininessValue = 64.0f;
//	updateMaterial(antMat);
//
//	glBindVertexArray(SphereVaoId);
//
//	// Calculam Orientarea (Sistemul de coordonate al furnicii)
//	// Axa UP este normala solului
//	glm::vec3 up = GetNormal(pos.x, pos.y);
//	// Vector provizoriu inainte
//	glm::vec3 forward_temp = glm::vec3(cos(heading), sin(heading), 0.0f);
//	// Axa RIGHT (Produs vectorial)
//	glm::vec3 right = glm::normalize(glm::cross(forward_temp, up));
//	// Axa FORWARD reala (recalculata sa fie tangenta la panta)
//	glm::vec3 forward = glm::normalize(glm::cross(up, right));
//
//	// Construim matricea de baza (Sistemul de coordonate local)
//	glm::mat4 matSystem = glm::mat4(1.0f);
//	matSystem[0] = glm::vec4(forward, 0.0f); // Axa X
//	matSystem[1] = glm::vec4(right, 0.0f);   // Axa Y
//	matSystem[2] = glm::vec4(up, 0.0f);      // Axa Z
//	matSystem[3] = glm::vec4(pos, 1.0f);     // Pozitia (Originea)
//
//	// Scalam toata furnica la o dimensiune rezonabila
//	matSystem = glm::scale(matSystem, glm::vec3(ant_size));
//
//	std::stack<glm::mat4> mvStack;
//	mvStack.push(matSystem); // Stiva contine acum baza
//
//	// TORACELE
//	mvStack.push(mvStack.top()); // Salvam starea (Centrul)
//
//	// Transformari locale pentru Torace
//	// Il turtim putin sa fie oval
//	mvStack.top() *= glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, 0.7f, 0.7f));
//
//	// Trimitem la Shader si Desenam
//	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvStack.top()));
//	glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, 0);
//
//	mvStack.pop(); // Revenim la starea "Centru" (stergem scalarea toracelui)
//
//	// CAPUL
//	mvStack.push(mvStack.top());
//
//	// Ne deplasam in fata (pe axa X locala a furnicii)
//	mvStack.top() *= glm::translate(glm::mat4(1.0f), glm::vec3(1.1f, 0.0f, 0.1f));
//	// Scalam capul (mai mic decat corpul)
//	mvStack.top() *= glm::scale(glm::mat4(1.0f), glm::vec3(0.7f, 0.7f, 0.7f));
//
//	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvStack.top()));
//	glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, 0);
//
//	mvStack.pop();
//
//	// ABDOMENUL
//	mvStack.push(mvStack.top());
//
//	// Ne deplasam in spate (pe axa -X locala)
//	mvStack.top() *= glm::translate(glm::mat4(1.0f), glm::vec3(-1.4f, 0.0f, 0.2f));
//	// Rotim putin abdomenul in jos (natural)
//	mvStack.top() *= glm::rotate(glm::mat4(1.0f), glm::radians(-15.0f), glm::vec3(0, 1, 0));
//	// Scalam abdomenul (mare si bulbucat)
//	mvStack.top() *= glm::scale(glm::mat4(1.0f), glm::vec3(1.6f, 1.2f, 1.2f));
//
//	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvStack.top()));
//	glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, 0);
//
//	mvStack.pop();
//
//	// PICIOARELE
//	// Configuram pozitiile celor 3 perechi de picioare pe lungimea corpului
//	float legX[3] = { 0.5f, 0.0f, -0.5f }; // Fata, Mijloc, Spate
//
//	// Unghiurile picioarelor (sa nu stea drepte ca la avion)
//	float legAngles[3] = { -45.0f, 0.0f, 45.0f };
//
//	for (int i = 0; i < 3; i++) {
//
//		// --- PICIOR STANGA ---
//		mvStack.push(mvStack.top()); // Plecam de la Centru
//
//		// 1. Mergem la "umarul" stang
//		mvStack.top() *= glm::translate(glm::mat4(1.0f), glm::vec3(legX[i], 0.5f, -1.f));
//
//		// 2. Rotim piciorul spre directia lui (fata/mijloc/spate)
//		mvStack.top() *= glm::rotate(glm::mat4(1.0f), glm::radians(legAngles[i]), glm::vec3(0, 0, 1));
//
//		// 3. Rotim piciorul in jos (sa atinga pamantul) - "Aplecare"
//		// Rotim in jurul axei X locale (rosie)
//		mvStack.top() *= glm::rotate(glm::mat4(1.0f), glm::radians(45.0f), glm::vec3(1, 0, 0));
//
//		// 4. Desenam piciorul (o sfera foarte alungita pe Z)
//		mvStack.top() *= glm::scale(glm::mat4(1.0f), glm::vec3(0.1f, 0.1f, 1.5f));
//
//		glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvStack.top()));
//		glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, 0);
//
//		mvStack.pop();
//
//
//		// --- PICIOR DREAPTA ---
//		mvStack.push(mvStack.top()); // Plecam de la Centru
//
//		// 1. Mergem la "umarul" drept (Y negativ)
//		mvStack.top() *= glm::translate(glm::mat4(1.0f), glm::vec3(legX[i], -0.5f, -1.f));
//
//		// 2. Rotim spre directie (negativ pentru simetrie)
//		mvStack.top() *= glm::rotate(glm::mat4(1.0f), glm::radians(-legAngles[i]), glm::vec3(0, 0, 1));
//
//		// 3. Rotim in jos (invers pe axa X)
//		mvStack.top() *= glm::rotate(glm::mat4(1.0f), glm::radians(-45.0f), glm::vec3(1, 0, 0));
//
//		// 4. Scalam
//		mvStack.top() *= glm::scale(glm::mat4(1.0f), glm::vec3(0.1f, 0.1f, 1.5f));
//
//		glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, glm::value_ptr(mvStack.top()));
//		glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, 0);
//
//		mvStack.pop();
//	}
//}
//
//void DestroyGroundVBO(void)
//{
//	glDisableVertexAttribArray(2);
//	glDisableVertexAttribArray(1);
//	glDisableVertexAttribArray(0);
//
//	// Stergerea bufferelor de date
//	glBindBuffer(GL_ARRAY_BUFFER, 0);
//	glDeleteBuffers(1, &GroundVboId);
//	glDeleteBuffers(1, &GroundEboId);
//
//	// Eliberarea VAO-ului
//	glBindVertexArray(0);
//	glDeleteVertexArrays(1, &GroundVaoId);
//}
//
//void DestroySphereVBO(void) {
//	glDisableVertexAttribArray(2);
//	glDisableVertexAttribArray(1);
//	glDisableVertexAttribArray(0);
//
//	// Stergerea bufferelor de date
//	glBindBuffer(GL_ARRAY_BUFFER, 0);
//	glDeleteBuffers(1, &SphereVboId);
//	glDeleteBuffers(1, &SphereEboId);
//
//	// Eliberarea VAO-ului
//	glBindVertexArray(0);
//	glDeleteVertexArrays(1, &SphereVaoId);
//}
//
//void DestroyVBO() {
//	glBindVertexArray(GroundVaoId);
//	DestroyGroundVBO();
//	glBindVertexArray(SphereVaoId);
//	DestroySphereVBO();
//}
//
//void CreateShaders(void)
//{
//	ProgramId = LoadShaders("Shader_3.vert", "Shader_3.frag");
//	glUseProgram(ProgramId);
//}
//
//void DestroyShaders(void)
//{
//	glDeleteProgram(ProgramId);
//}
//
//void Initialize(void)
//{
//	//rgb01(0.729, 0.784, 0.961)
//	glClearColor(0.729f, 0.784f, 0.961f, 1.0f); // culoarea de fond a ecranului
//	CreateGroundVBO();
//	CreateSphereVBO();
//	CreateShaders();
//
//	// 1. Setari Material Sol
//	groundMat.emission = glm::vec3(0.0f);
//	groundMat.ambient = glm::vec3(0.15f, 0.1f, 0.05f);
//	groundMat.diffuse = glm::vec3(0.4f, 0.25f, 0.15f);
//	groundMat.specular = glm::vec3(0.1f); // reflexie slaba
//	groundMat.shininessValue = 2.f;
//
//	// 2. Setari Lumina (o sursa alba, sus)
//	mainLight.position = glm::vec4(0.0f, 0.0f, 300.0f, 1.0f); // Pozitie inalta
//	mainLight.ambient = glm::vec3(0.2f);
//	mainLight.diffuse = glm::vec3(1.f);
//	mainLight.specular = glm::vec3(1.0f);
//	mainLight.attenuation = glm::vec3(1.0f, 0.0f, 0.0f); // Fara pierdere de intensitate pe distanta
//
//	viewLocation = glGetUniformLocation(ProgramId, "view");
//	projLocation = glGetUniformLocation(ProgramId, "projection");
//	obsLocation = glGetUniformLocation(ProgramId, "obsShader");
//	modelMatrixLocation = glGetUniformLocation(ProgramId, "modelMatrix");
//	codColLocation = glGetUniformLocation(ProgramId, "codCol");
//}
//
//void DrawGroundPoints() {
//	glPointSize(3.0f);              // Setam dimensiunea punctului
//	glEnable(GL_POINT_SMOOTH);      // Facem punctele rotunde
//
//	glDrawElements(GL_POINTS, NR_IND_GROUND, GL_UNSIGNED_INT, (void*)(0));
//}
//
//void DrawGroundTriangles() {
//	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Modul "linii/wireframe"
//	glLineWidth(1.2f); // Linii subtiri pentru grila
//	glDrawElements(GL_TRIANGLES, NR_IND_GROUND, GL_UNSIGNED_INT, (void*)(0));
//}
//
//void RenderFunction(void) {
//	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
//	glEnable(GL_DEPTH_TEST);
//
//	// observatorul se deplaseaza pe sfera
//	obsX = refX + dist * cos(alpha) * cos(beta);
//	obsY = refY + dist * cos(alpha) * sin(beta);
//	obsZ = refZ + dist * sin(alpha);
//
//	// Matricea de vizualizare
//	glm::vec3 obs = glm::vec3(obsX, obsY, obsZ);      // Pozitia camerei
//	glm::vec3 pctRef = glm::vec3(refX, refY, refZ);   // Punctul spre care ne uitam
//	glm::vec3 vert = glm::vec3(vX, vY, vZ);           // Verticala (Up vector)
//	view = glm::lookAt(obs, pctRef, vert);
//	glUniformMatrix4fv(viewLocation, 1, GL_FALSE, &view[0][0]);
//
//	// Realizarea proiectiei;
//	projection = glm::infinitePerspective(fov, winWidth / winHeight, dNear);
//	glUniformMatrix4fv(projLocation, 1, GL_FALSE, &projection[0][0]);
//
//	// Matricea de modelare pentru sol; nu modifica cu nimic, doar pentru shader sa fie consistent
//	glm::mat4 groundModel = glm::mat4(1.0f);
//	glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, &groundModel[0][0]);
//	
//	updateLight(mainLight);    // Trimitem setarile sursei de lumina
//	updateMaterial(groundMat); // Trimitem proprietatile solului
//	
//	// 3. Pozitia observatorului
//	glUniform3f(obsLocation, obsX, obsY, obsZ);
//
//	// Randarea solului
//	glUniform1i(codColLocation, 0);
//	glBindVertexArray(GroundVaoId);
//	glDrawElements(GL_TRIANGLES, NR_IND_GROUND, GL_UNSIGNED_INT, (void*)(0));
//
//	if (RENDER_TRIANGLES) {
//		glUniform1i(codColLocation, 1); // Fortam culoarea neagra in shader
//		DrawGroundTriangles();
//		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
//	}
//
//	if (RENDER_POINTS) {
//		glUniform1i(codColLocation, 1);
//		DrawGroundPoints();
//	}
//
//	antPos.z = GetHeight(antPos.x, antPos.y) + antLegOffset;
//	DrawAnt(antPos, antHeading, antSize);
//	
//	glutSwapBuffers();
//}
//
//void Cleanup(void)
//{
//	DestroyShaders();
//	DestroyVBO();
//}
//
//int main(int argc, char* argv[])
//{
//	glutInit(&argc, argv);
//	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
//	glutInitWindowPosition(100, 100); // pozitia initiala a ferestrei
//	glutInitWindowSize(600, 600); //dimensiunile ferestrei
//	glutCreateWindow("Musuroi Furnici v4.0"); // titlul ferestrei
//	glewInit(); // nu uitati de initializare glew; trebuie initializat inainte de a a initializa desenarea
//	Initialize();
//
//	glutDisplayFunc(RenderFunction);		//  Desenarea scenei in fereastra;
//	glutIdleFunc(RenderFunction);			//	Asigura rularea continua a randarii;
//	glutKeyboardFunc(ProcessNormalKeys);	//	Functii ce proceseaza inputul de la tastatura utilizatorului;
//	glutSpecialFunc(ProcessSpecialKeys);
//	glutCloseFunc(Cleanup);
//
//	glutMainLoop();
//}