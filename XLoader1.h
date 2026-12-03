#ifndef __XLOADER1_H__
#define __XLOADER1_H__

struct Vector
{
	float x;
	float y;
	float z;
};

struct MeshFace
{
	DWORD  nFaceVertexIndices;
	DWORD *faceVertexIndices;
};

struct FaceSet
{
	DWORD numFaces;
	DWORD first;
	DWORD second;
	DWORD third;
};

struct FaceIndexed
{
	DWORD first;
	DWORD second;
	DWORD third;
};

struct Coords2d
{
	float u;
	float v;
};

class Mesh1
{
private:
	LPDIRECTXFILE           lp_DXFile;
	LPDIRECTXFILEENUMOBJECT lp_DXFileEnumObject;

	LPDIRECTXFILEOBJECT     lp_DXFONormals;
	LPDIRECTXFILEOBJECT     lp_DXFOTexCoords;
	LPDIRECTXFILEOBJECT     lp_DXFOMatList;
	LPDIRECTXFILEOBJECT     lp_DXFOMaterial;
	LPDIRECTXFILEOBJECT     lp_DXFOTextFileName;

	LPDIRECTXFILEDATA       lp_DXFDMatrix;
	LPDIRECTXFILEDATA       lp_DXFDMesh;
	LPDIRECTXFILEDATA       lp_DXFDNormals;
	LPDIRECTXFILEDATA       lp_DXFDTexCoords;
	LPDIRECTXFILEDATA       lp_DXFDMatList;
	LPDIRECTXFILEDATA       lp_DXFDMaterial;
	LPDIRECTXFILEDATA       lp_DXFDTextFileName;

	LPGUID                  lp_GUID;

	char                   *szDXFileName;

	LPCSTR                  szframeMatrix;
	LPCSTR                  sznVertices;
	LPCSTR                  szvertices;
	LPCSTR                  sznFaces;
	LPCSTR                  szfaces;
	LPCSTR                  sznormals;
	LPCSTR                  sztextureCoords;
	LPCSTR                  szfilename;

	DWORD                   dummySize;
	DWORD                  *numVertices;
	DWORD                  *numFaces;

	LPVOID                  frameMatrix;
	LPVOID                  vertices;
	LPVOID                  faces;
	LPVOID                  normals;
	LPVOID                  textureCoords;
	LPVOID                  filename;

	// Source:
	DWORD        npVertices;      // Количество оригинальных вертексов.
	Vector      *pvertices;       // Вектора вертексов.
	Vector      *pnormals;        // Вектора нормалей.
	Coords2d    *ptextureCoords;  // Текстурные координаты.
	DWORD        npFaces;         // Количество оригинальных фейсов.
	FaceIndexed *pfaces;          // Индексы фейсов (свой формат).
	// Converted:
	DWORD        nVertices;       // Количество сконверченых вертексов.
	D3DVERTEX   *verticesD3D;     // Массив сконверченных вертексов.
protected:
public:
	Mesh1();
	~Mesh1();
	void  ReadMesh();             // Чтение файла.
	void  LoadMesh();             // Запись считанного файла (сырые параметры).
	void  ConvertMesh1();         // Конвертация в нормальный меш.
	DWORD AskMemoryLength();      // Запрос размера памяти под D3DVERTEX*.
	void  ReadD3DMesh(D3DVERTEX *varray); // Запись D3DVERTEX*.
};

#endif

