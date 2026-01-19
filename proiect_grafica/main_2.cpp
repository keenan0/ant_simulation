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
//
////////////////////////////////////////
//
//GLuint
//GroundVaoId,
//GroundVboId,
//GroundEboId,
//ProgramId;
//
//GLuint	
//	viewLocation,
//	projLocation,
//	codColLocation,
//	modelMatrixLocation;
//
//glm::mat4
//	view, projection;
//
//const bool RENDER_POINTS = false;
//const bool RENDER_TRIANGLES = false;
//
//const int grid_size = 50; // Dimensiunea chunk-ului de pamant randat
//const float step = 10.f; // Distantele dintre varfuri adiacente
//const int NR_VERT_GROUND = grid_size * grid_size; // Numarul total de varfuri din chunk
//const int NR_IND_GROUND = (grid_size - 1) * (grid_size - 1) * 6; // Numarul de indici necesari pentru a desena triunghiurile solului. 
//
//const float hill_height = 100.0f;
//const float hill_spread = 80.0f;
//const float noise_amp = 3.0f;
//const float noise_freq = 0.1f;
//
//// Bufferul pentru varfuri. * 4 din cauza coordonatelor x y z w
//GLfloat groundVertices[NR_VERT_GROUND * 4];
//
//// Bufferul pentru culori. * 4 din cauza r g b a
//GLfloat groundColors[NR_VERT_GROUND * 4];
//
//// Bufferul pentru indici.
//GLuint groundIndices[NR_IND_GROUND];
//
//// Valoarea lui pi;
//float const PI = 3.141592;
////	Elemente pentru matricea de vizualizare;
//float refX = 0.0f, refY = 0.0f, refZ = 0.0f,
//obsX, obsY, obsZ,
//vX = 0.0f, vY = 0.0f, vZ = 1.0f;
////	Elemente pentru deplasarea pe sfera;
//float alpha = 0.0f, beta = 0.0f, dist = 200.0f,
//incrAlpha1 = 0.01, incrAlpha2 = 0.01;
////	Elemente pentru matricea de proiectie;
//float
//winWidth = 800, winHeight = 600,
//dNear = 10.f, fov = 90.f * PI / 180;
//
//void ProcessNormalKeys(unsigned char key, int x, int y)
//{
//	switch (key) {
//	case '+':
//		dist -= 5.0;	//	Apasarea tastelor `+` si `-` schimba pozitia observatorului (se apropie / departeaza);
//		break;
//	case '-':
//		dist += 5.0;
//		break;
//	}
//	if (key == 27)
//		exit(0);
//}
//
//void ProcessSpecialKeys(int key, int xx, int yy)
//{
//	switch (key)				//	Procesarea tastelor 'LEFT', 'RIGHT', 'UP', 'DOWN';
//	{							//	duce la deplasarea observatorului pe suprafata sferica in jurul cubului;
//	case GLUT_KEY_LEFT:
//		beta -= 0.05;
//		break;
//	case GLUT_KEY_RIGHT:
//		beta += 0.05;
//		break;
//	case GLUT_KEY_UP:
//		alpha += incrAlpha1;
//		if (abs(alpha - PI / 2) < 0.05)
//		{
//			incrAlpha1 = 0.f;
//		}
//		else
//		{
//			incrAlpha1 = 0.01f;
//		}
//		break;
//	case GLUT_KEY_DOWN:
//		alpha -= incrAlpha2;
//		if (abs(alpha + PI / 2) < 0.05)
//		{
//			incrAlpha2 = 0.f;
//		}
//		else
//		{
//			incrAlpha2 = 0.01f;
//		}
//		break;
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
//float GetHeight(float x, float y) {
//	float distSq = x * x + y * y;
//
//	// Termenul Gaussian: a * exp( - (dist^2) / (2 * sigma^2) )
//	float gaussian = hill_height * exp(-distSq / (2.0f * hill_spread * hill_spread));
//
//	float noise = noise_amp * sin(x * noise_freq) * cos(y * noise_freq);
//
//	return gaussian + noise;
//}
//
//void CreateVBO(void) {
//	// Generarea coordonatelor pentru varfuri, impreuna cu culorile varfurilor
//	for (int i = 0; i < grid_size; ++i) {
//		for (int j = 0; j < grid_size; ++j) {
//			int index = i * grid_size + j;
//
//			float x = (j - grid_size / 2.0f) * step;
//			float y = (i - grid_size / 2.0f) * step;
//			float z = GetHeight(x, y);
//
//			groundVertices[index * 4 + 0] = x;
//			groundVertices[index * 4 + 1] = y;
//			groundVertices[index * 4 + 2] = z;
//			groundVertices[index * 4 + 3] = 1.f;
//
//			//float h_factor = z / 60.0f;
//			//groundColors[index * 4 + 0] = 0.4f + 0.15f * h_factor; // Maro deschis pe vârf
//			//groundColors[index * 4 + 1] = 0.25f + 0.1f * h_factor;
//			groundColors[index * 4 + 0] = 0.5f;
//			groundColors[index * 4 + 1] = 0.35f;
//			groundColors[index * 4 + 2] = 0.1f;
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
//	glBufferData(GL_ARRAY_BUFFER, sizeof(groundVertices) + sizeof(groundColors), NULL, GL_STATIC_DRAW);
//	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(groundVertices), groundVertices);
//	glBufferSubData(GL_ARRAY_BUFFER, sizeof(groundVertices), sizeof(groundColors), groundColors);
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
//}
//
//void DestroyVBO(void)
//{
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
//void CreateShaders(void)
//{
//	ProgramId = LoadShaders("example.vert", "example.frag");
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
//	glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // culoarea de fond a ecranului
//	CreateVBO();
//	CreateShaders();
//
//	viewLocation = glGetUniformLocation(ProgramId, "view");
//	projLocation = glGetUniformLocation(ProgramId, "projection");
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
//	glutCreateWindow("Musuroi Furnici"); // titlul ferestrei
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
//
