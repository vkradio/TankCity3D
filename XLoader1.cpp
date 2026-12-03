#include "pch.h"
#include "XLoader1.h"
#include "rmxftmpl.h"

// {3D82AB46-62DA-11cf-AB39-0020AF71E433}
DEFINE_GUID(DXFILEOBJ_Frame,
0x3D82AB46, 0x62DA, 0x11cf, 0xAB, 0x39, 0x00, 0x20, 0xAF, 0x71, 0xE4, 0x33);

// {F6F23F41-7686-11cf-8F52-0040333594A3}
DEFINE_GUID(DXFILEOBJ_FrameTransformMatrix,
0xF6F23F41, 0x7686, 0x11cf, 0x8F, 0x52, 0x00, 0x40, 0x33, 0x35, 0x94, 0xA3);

// {3D82AB44-62DA-11cf-AB39-0020AF71E433}
DEFINE_GUID(DXFILEOBJ_Mesh,
0x3d82ab44, 0x62da, 0x11cf, 0xab, 0x39, 0x00, 0x20, 0xaf, 0x71, 0xe4, 0x33);

// {F6F23F43-7686-11cf-8F52-0040333594A3}
DEFINE_GUID(DXFILEOBJ_MeshNormals,
0xF6F23F43, 0x7686, 0x11cf, 0x8F, 0x52, 0x00, 0x40, 0x33, 0x35, 0x94, 0xA3);

// {F6F23F40-7686-11cf-8F52-0040333594A3}
DEFINE_GUID(DXFILEOBJ_MeshTextureCoords,
0xF6F23F40, 0x7686, 0x11cf, 0x8F, 0x52, 0x00, 0x40, 0x33, 0x35, 0x94, 0xA3);

// {B8D65549-D7C9-4995-89CF-53A9A8B031E3}
DEFINE_GUID(DXFILEOBJ_VertexDuplicationIndices, 
0xb8d65549, 0xd7c9, 0x4995, 0x89, 0xcf, 0x53, 0xa9, 0xa8, 0xb0, 0x31, 0xe3);

// {F6F23F42-7686-11cf-8F52-0040333594A3}
DEFINE_GUID(DXFILEOBJ_MeshMaterialList,
0xF6F23F42, 0x7686, 0x11cf, 0x8F, 0x52, 0x00, 0x40, 0x33, 0x35, 0x94, 0xA3);

// {3D82AB4D-62DA-11cf-AB39-0020AF71E433}
DEFINE_GUID(DXFILEOBJ_Material,
0x3D82AB4D, 0x62DA, 0x11cf, 0xAB, 0x39, 0x00, 0x20, 0xAF, 0x71, 0xE4, 0x33);

// {A42790E1-7810-11cf-8F52-0040333594A3}
DEFINE_GUID(DXFILEOBJ_TextureFilename,
0xA42790E1, 0x7810, 0x11cf, 0x8F, 0x52, 0x00, 0x40, 0x33, 0x35, 0x94, 0xA3);

/*
 *   Конструктор - пустой.
 */
Mesh1::Mesh1()
{
}

/*
 *   Деструктор - уборка мусора.
 */
Mesh1::~Mesh1()
{
	if (npFaces != 0)
	{
		/*for (DWORD i = 0; i < npFaces; i++)
			if ((pfaces+i)->faceVertexIndices)
				free((pfaces+i)->faceVertexIndices);*/
		if (pfaces)
			free(pfaces);
	}
	if (pvertices)
		free(pvertices);
	if (pnormals)
		free(pnormals);
	if (ptextureCoords)
		free(ptextureCoords);
	if (verticesD3D)
		free(verticesD3D);
}

/*
 *   Mesh1::LoadMesh
 *   Загрузка сырых параметров меша для обработки.
 */
void Mesh1::LoadMesh()//(DWORD nver, Vector *ver, Vector *nor, Coords2d *crd, DWORD nfac, LPVOID fac)
{
	DWORD i;
	// Запись пространственных координат вертексов:
	npVertices = (*numVertices);//nver;
	pvertices = (Vector*)malloc(npVertices * sizeof(Vector));
	CopyMemory(pvertices, /*ver*/vertices, npVertices * sizeof(Vector));
	// Запись векторов нормалей:
	pnormals = (Vector*)malloc(npVertices * sizeof(Vector));
	CopyMemory(pnormals, /*nor*/normals, npVertices * sizeof(Vector));
	// Запись текстурных координат:
	ptextureCoords = (Coords2d*)malloc(npVertices * sizeof(Coords2d));
	CopyMemory(ptextureCoords, /*crd*/textureCoords, npVertices * sizeof(Coords2d));
	// Запись индексов фейсов:
	npFaces = (*numFaces);//nfac;
	/*pfaces = (MeshFace*)malloc(npFaces * sizeof(MeshFace));
	for (i = 0; i < npFaces; i++)
	{
		(pfaces+i)->nFaceVertexIndices = 3;
		(pfaces+i)->faceVertexIndices = (DWORD*)malloc(3 * sizeof(DWORD));
		CopyMemory((pfaces+i)->faceVertexIndices, (BYTE*)(/*fac*//*faces)+(i * 4 * sizeof(DWORD))+sizeof(DWORD), 3 * sizeof(DWORD));
	}*/
	pfaces = (FaceIndexed*)malloc(npFaces * sizeof(FaceIndexed));
	for (i = 0; i < npFaces; i++)
	{
		(pfaces+i)->first  = ((FaceSet*)faces+i)->first;
		(pfaces+i)->second = ((FaceSet*)faces+i)->second;
		(pfaces+i)->third  = ((FaceSet*)faces+i)->third;
	}
}

/*
 *   Mesh1::ConvertMesh1
 *   Конвертация сырого меша в формат монолитного массива D3DVERTEX.
 */
void Mesh1::ConvertMesh1()
{
	DWORD i;

	nVertices = npFaces * 3;
	verticesD3D = (D3DVERTEX*)malloc(nVertices * sizeof(D3DVERTEX));
	ZeroMemory(verticesD3D, nVertices * sizeof(D3DVERTEX));
	for (i = 0; i < npFaces; i++)
	{
		(verticesD3D+(3 * i))->x = (pvertices+((pfaces+i)->first))->x / 100.0f;
		(verticesD3D+(3 * i))->y = (pvertices+((pfaces+i)->first))->z / 100.0f;
		(verticesD3D+(3 * i))->z = -(pvertices+((pfaces+i)->first))->y / 100.0f;
		(verticesD3D+(3 * i))->nx = (pnormals+((pfaces+i)->first))->x;
		(verticesD3D+(3 * i))->ny = (pnormals+((pfaces+i)->first))->z;
		(verticesD3D+(3 * i))->nz = -(pnormals+((pfaces+i)->first))->y;
		(verticesD3D+(3 * i))->tu = (ptextureCoords+((pfaces+i)->first))->u;
		(verticesD3D+(3 * i))->tv = (ptextureCoords+((pfaces+i)->first))->v;

		(verticesD3D+(3 * i)+1)->x = (pvertices+((pfaces+i)->second))->x / 100.0f;
		(verticesD3D+(3 * i)+1)->y = (pvertices+((pfaces+i)->second))->z / 100.0f;
		(verticesD3D+(3 * i)+1)->z = -(pvertices+((pfaces+i)->second))->y / 100.0f;
		(verticesD3D+(3 * i)+1)->nx = (pnormals+((pfaces+i)->second))->x;
		(verticesD3D+(3 * i)+1)->ny = (pnormals+((pfaces+i)->second))->z;
		(verticesD3D+(3 * i)+1)->nz = -(pnormals+((pfaces+i)->second))->y;
		(verticesD3D+(3 * i)+1)->tu = (ptextureCoords+((pfaces+i)->second))->u;
		(verticesD3D+(3 * i)+1)->tv = (ptextureCoords+((pfaces+i)->second))->v;

		(verticesD3D+(3 * i)+2)->x = (pvertices+((pfaces+i)->third))->x / 100.0f;
		(verticesD3D+(3 * i)+2)->y = (pvertices+((pfaces+i)->third))->z / 100.0f;
		(verticesD3D+(3 * i)+2)->z = -(pvertices+((pfaces+i)->third))->y / 100.0f;
		(verticesD3D+(3 * i)+2)->nx = (pnormals+((pfaces+i)->third))->x;
		(verticesD3D+(3 * i)+2)->ny = (pnormals+((pfaces+i)->third))->z;
		(verticesD3D+(3 * i)+2)->nz = -(pnormals+((pfaces+i)->third))->y;
		(verticesD3D+(3 * i)+2)->tu = (ptextureCoords+((pfaces+i)->third))->u;
		(verticesD3D+(3 * i)+2)->tv = (ptextureCoords+((pfaces+i)->third))->v;
	}
}

/*
 *   Mesh1::AskMemoryLength
 *   Запрос длины обработанного меша в байтах.
 */
DWORD Mesh1::AskMemoryLength()
{
	return (nVertices * sizeof(D3DVERTEX));
}

/*
 *   Mesh1::ReadD3DMesh
 *   Копирование обработанного меша во внешнюю переменную.
 */
void Mesh1::ReadD3DMesh(D3DVERTEX *varray)
{
	CopyMemory(varray, verticesD3D, nVertices * sizeof(D3DVERTEX));
}

void Mesh1::ReadMesh()
{
	HRESULT hr;

	szDXFileName              = "test3.x";
	szframeMatrix             = "frameMatrix";
	sznVertices               = "nVertices";
	szvertices                = "vertices";
	sznFaces                  = "nFaces";
	szfaces                   = "faces";
	sznormals                 = "normals";
	sztextureCoords           = "textureCoords";
	szfilename                = "filename";

	GUID g;
	g.Data1 = 0xF6F23F41;
	g.Data2 = 0x7686;
	g.Data3 = 0x11cf;
	g.Data4[0] = 0x8F;
	g.Data4[1] = 0x52;
	g.Data4[2] = 0x00;
	g.Data4[3] = 0x40;
	g.Data4[4] = 0x33;
	g.Data4[5] = 0x35;
	g.Data4[6] = 0x94;
	g.Data4[7] = 0xA3;
	REFGUID rg = g;

	LPCSTR str = "mat1";

	DirectXFileCreate(&lp_DXFile);
	hr = lp_DXFile->RegisterTemplates(D3DRM_XTEMPLATES, D3DRM_XTEMPLATE_BYTES);
	hr = lp_DXFile->CreateEnumObject(szDXFileName, DXFILELOAD_FROMFILE, &lp_DXFileEnumObject);
	hr = lp_DXFileEnumObject->GetNextDataObject(&lp_DXFDMatrix);
	hr = lp_DXFDMatrix->GetData(szframeMatrix, &dummySize, &frameMatrix);
	hr = lp_DXFileEnumObject->GetNextDataObject(&lp_DXFDMesh);
		hr = lp_DXFDMesh->GetData(sznVertices, &dummySize, (void**)&numVertices);
		hr = lp_DXFDMesh->GetData(szvertices, &dummySize, &vertices);
		hr = lp_DXFDMesh->GetData(sznFaces, &dummySize, (void**)&numFaces);
		hr = lp_DXFDMesh->GetData(szfaces, &dummySize, &faces);
		hr = lp_DXFDMesh->GetNextObject(&lp_DXFONormals);
			hr = lp_DXFONormals->QueryInterface(IID_IDirectXFileData, (void**)&lp_DXFDNormals);
			hr = lp_DXFDNormals->GetData(sznormals, &dummySize, &normals);
		hr = lp_DXFDMesh->GetNextObject(&lp_DXFOTexCoords);
			hr = lp_DXFOTexCoords->QueryInterface(IID_IDirectXFileData, (void**)&lp_DXFDTexCoords);
			hr = lp_DXFDTexCoords->GetData(sztextureCoords, &dummySize, &textureCoords);
		hr = lp_DXFDMesh->GetNextObject(&lp_DXFOMatList);
			hr = lp_DXFOMatList->QueryInterface(IID_IDirectXFileData, (void**)&lp_DXFDMatList);
			hr = lp_DXFDMatList->GetNextObject(&lp_DXFOMaterial);
				hr = lp_DXFOMaterial->QueryInterface(IID_IDirectXFileData, (void**)&lp_DXFDMaterial);
				hr = lp_DXFDMaterial->GetNextObject(&lp_DXFOTextFileName);
					hr = lp_DXFOTextFileName->QueryInterface(IID_IDirectXFileData, (void**)&lp_DXFDTextFileName);
					hr = lp_DXFDTextFileName->GetData(szfilename, &dummySize, &filename);

/*	if (lp_DXFileData[0])
		hr = lp_DXFileData[0]->Release();
	if (lp_DXFileEnumObject)
		hr = lp_DXFileEnumObject->Release();
	if (lp_DXFile)
		hr = lp_DXFile->Release();*/
}


