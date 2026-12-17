///////////////////////////////////////////////////////////////////////////////
// scenemanager.cpp
// ============
// manage the preparing and rendering of 3D scenes - textures, materials, lighting
//
//  AUTHOR: Brian Battersby - SNHU Instructor / Computer Science
//	Created for CS-330-Computational Graphics and Visualization, Nov. 1st, 2023
///////////////////////////////////////////////////////////////////////////////

#include "SceneManager.h"
#include "DeskLamp.h"
#include "DesktopObjects.h"

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#endif

#include <glm/gtx/transform.hpp>

// declaration of global variables
namespace
{
	const char* g_ModelName = "model";
	const char* g_ColorValueName = "objectColor";
	const char* g_TextureValueName = "objectTexture";
	const char* g_UseTextureName = "bUseTexture";
	const char* g_UseLightingName = "bUseLighting";
}

/***********************************************************
 *  SceneManager()
 *
 *  The constructor for the class
 ***********************************************************/
SceneManager::SceneManager(ShaderManager *pShaderManager)
{
	m_pShaderManager = pShaderManager;
	m_basicMeshes = new ShapeMeshes();
}

/***********************************************************
 *  ~SceneManager()
 *
 *  The destructor for the class
 ***********************************************************/
SceneManager::~SceneManager()
{
	DestroyGLTextures();
	m_pShaderManager = NULL;
	delete m_basicMeshes;
	m_basicMeshes = NULL;
}

/***********************************************************
 *  CreateGLTexture()
 *
 *  This method is used for loading textures from image files,
 *  configuring the texture mapping parameters in OpenGL,
 *  generating the mipmaps, and loading the read texture into
 *  the next available texture slot in memory.
 ***********************************************************/
bool SceneManager::CreateGLTexture(const char* filename, std::string tag)
{
	if (m_loadedTextures >= kMaxTextures) return false;
	int width = 0;
	int height = 0;
	int colorChannels = 0;
	GLuint textureID = 0;

	// indicate to always flip images vertically when loaded
	stbi_set_flip_vertically_on_load(true);

	// try to parse the image data from the specified image file
	unsigned char* image = stbi_load(
		filename,
		&width,
		&height,
		&colorChannels,
		0);

	// if the image was successfully read from the image file
	if (image)
	{
		std::cout << "Successfully loaded image:" << filename << ", width:" << width << ", height:" << height << ", channels:" << colorChannels << std::endl;

		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_2D, textureID);

		// set the texture wrapping parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		// set texture filtering parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// if the loaded image is in RGB format
		if (colorChannels == 3)
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
		// if the loaded image is in RGBA format - it supports transparency
		else if (colorChannels == 4)
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);
		else
		{
			std::cout << "Not implemented to handle image with " << colorChannels << " channels" << std::endl;
			stbi_image_free(image);
			glDeleteTextures(1, &textureID);
			return false;
		}

		// generate the texture mipmaps for mapping textures to lower resolutions
		glGenerateMipmap(GL_TEXTURE_2D);

		// free the image data from local memory
		stbi_image_free(image);
		glBindTexture(GL_TEXTURE_2D, 0); // Unbind the texture

		// register the loaded texture and associate it with the special tag string
		m_textureIDs[m_loadedTextures].ID = textureID;
		m_textureIDs[m_loadedTextures].tag = tag;
		m_loadedTextures++;

		return true;
	}

	std::cout << "Could not load image:" << filename << std::endl;

	// Error loading the image
	return false;
}

/***********************************************************
 *  BindGLTextures()
 *
 *  This method is used for binding the loaded textures to
 *  OpenGL texture memory slots.  There are up to 16 slots.
 ***********************************************************/
void SceneManager::BindGLTextures()
{
	for (int i = 0; i < m_loadedTextures; i++)
	{
		// bind textures on corresponding texture units
		glActiveTexture(GL_TEXTURE0 + i);
		glBindTexture(GL_TEXTURE_2D, m_textureIDs[i].ID);
	}
}

/***********************************************************
 *  DestroyGLTextures()
 *
 *  This method is used for freeing the memory in all the
 *  used texture memory slots.
 ***********************************************************/
void SceneManager::DestroyGLTextures()
{
	for (int i = 0; i < m_loadedTextures; i++)
	{
		glDeleteTextures(1, &m_textureIDs[i].ID);
	}
	m_loadedTextures = 0;
}

/***********************************************************
 *  FindTextureID()
 *
 *  This method is used for getting an ID for the previously
 *  loaded texture bitmap associated with the passed in tag.
 ***********************************************************/
int SceneManager::FindTextureID(std::string tag)
{
	int textureID = -1;
	int index = 0;
	bool bFound = false;

	while ((index < m_loadedTextures) && (bFound == false))
	{
		if (m_textureIDs[index].tag.compare(tag) == 0)
		{
			textureID = m_textureIDs[index].ID;
			bFound = true;
		}
		else
			index++;
	}

	return(textureID);
}

/***********************************************************
 *  FindTextureSlot()
 *
 *  This method is used for getting a slot index for the previously
 *  loaded texture bitmap associated with the passed in tag.
 ***********************************************************/
int SceneManager::FindTextureSlot(std::string tag)
{
	int textureSlot = -1;
	int index = 0;
	bool bFound = false;

	while ((index < m_loadedTextures) && (bFound == false))
	{
		if (m_textureIDs[index].tag.compare(tag) == 0)
		{
			textureSlot = index;
			bFound = true;
		}
		else
			index++;
	}

	return(textureSlot);
}

/***********************************************************
 *  FindMaterial()
 *
 *  This method is used for getting a material from the previously
 *  defined materials list that is associated with the passed in tag.
 ***********************************************************/
bool SceneManager::FindMaterial(std::string tag, OBJECT_MATERIAL& material)
{
	if (m_objectMaterials.size() == 0)
	{
		return(false);
	}

	int index = 0;
	bool bFound = false;
	while ((index < m_objectMaterials.size()) && (bFound == false))
	{
		if (m_objectMaterials[index].tag.compare(tag) == 0)
		{
			bFound = true;
			material.diffuseColor = m_objectMaterials[index].diffuseColor;
			material.specularColor = m_objectMaterials[index].specularColor;
			material.shininess = m_objectMaterials[index].shininess;
		}
		else
		{
			index++;
		}
	}

	return bFound;
}

/***********************************************************
 *  SetTransformations()
 *
 *  This method is used for setting the transform buffer
 *  using the passed in transformation values.
 ***********************************************************/
void SceneManager::SetTransformations(
	glm::vec3 scaleXYZ,
	float XrotationDegrees,
	float YrotationDegrees,
	float ZrotationDegrees,
	glm::vec3 positionXYZ)
{
	// variables for this method
	glm::mat4 modelView;
	glm::mat4 scale;
	glm::mat4 rotationX;
	glm::mat4 rotationY;
	glm::mat4 rotationZ;
	glm::mat4 translation;

	// set the scale value in the transform buffer
	scale = glm::scale(scaleXYZ);
	// set the rotation values in the transform buffer
	rotationX = glm::rotate(glm::radians(XrotationDegrees), glm::vec3(1.0f, 0.0f, 0.0f));
	rotationY = glm::rotate(glm::radians(YrotationDegrees), glm::vec3(0.0f, 1.0f, 0.0f));
	rotationZ = glm::rotate(glm::radians(ZrotationDegrees), glm::vec3(0.0f, 0.0f, 1.0f));
	// set the translation value in the transform buffer
	translation = glm::translate(positionXYZ);

	modelView = translation * rotationZ * rotationY * rotationX * scale;

	if (NULL != m_pShaderManager)
	{
		m_pShaderManager->setMat4Value(g_ModelName, modelView);
	}
}

/***********************************************************
 *  SetShaderColor()
 *
 *  This method is used for setting the passed in color
 *  into the shader for the next draw command
 ***********************************************************/
void SceneManager::SetShaderColor(
	float redColorValue,
	float greenColorValue,
	float blueColorValue,
	float alphaValue)
{
	// variables for this method
	glm::vec4 currentColor;

	currentColor.r = redColorValue;
	currentColor.g = greenColorValue;
	currentColor.b = blueColorValue;
	currentColor.a = alphaValue;

	if (NULL != m_pShaderManager)
	{
		m_pShaderManager->setIntValue(g_UseTextureName, false);
		m_pShaderManager->setVec4Value(g_ColorValueName, currentColor);
	}
}

/***********************************************************
 *  SetShaderTexture()
 *
 *  This method is used for setting the texture data
 *  associated with the passed in ID into the shader.
 ***********************************************************/
void SceneManager::SetShaderTexture(
	std::string textureTag)
{
	if (NULL != m_pShaderManager)
	{
		const int textureID = FindTextureSlot(textureTag);
		if (textureID < 0) return; // Preserve the fallback color.
		m_pShaderManager->setIntValue(g_UseTextureName, true);
		m_pShaderManager->setSampler2DValue(g_TextureValueName, textureID);
	}
}

/***********************************************************
 *  SetTextureUVScale()
 *
 *  This method is used for setting the texture UV scale
 *  values into the shader.
 ***********************************************************/
void SceneManager::SetTextureUVScale(float u, float v)
{
	if (NULL != m_pShaderManager)
	{
		m_pShaderManager->setVec2Value("UVscale", glm::vec2(u, v));
	}
}

/***********************************************************
 *  SetShaderMaterial()
 *
 *  This method is used for passing the material values
 *  into the shader.
 ***********************************************************/
void SceneManager::SetShaderMaterial(
	std::string materialTag)
{
	if (m_objectMaterials.size() > 0)
	{
		OBJECT_MATERIAL material;
		bool bReturn = false;

		bReturn = FindMaterial(materialTag, material);
		if (bReturn == true)
		{
			m_pShaderManager->setVec3Value("material.diffuseColor", material.diffuseColor);
			m_pShaderManager->setVec3Value("material.specularColor", material.specularColor);
			m_pShaderManager->setFloatValue("material.shininess", material.shininess);
		}
	}
}

/**************************************************************/
/*** STUDENTS CAN MODIFY the code in the methods BELOW for  ***/
/*** preparing and rendering their own 3D replicated scenes.***/
/*** Please refer to the code in the OpenGL sample project  ***/
/*** for assistance.                                        ***/
/**************************************************************/



/***********************************************************
 * PrepareScene()
 *
 * Load the basic meshes needed to construct the desk lamp.
 * Each mesh is loaded once and reused with transformations.
 ***********************************************************/
void SceneManager::PrepareScene()
{
	m_basicMeshes->LoadPlaneMesh();
	m_basicMeshes->LoadCylinderMesh();
	m_basicMeshes->LoadConeMesh();
	m_basicMeshes->LoadSphereMesh();
	m_basicMeshes->LoadBoxMesh();
	m_basicMeshes->LoadTorusMesh();
	m_basicMeshes->LoadTaperedCylinderMesh();
	LoadSceneTextures();
	DefineMaterials();
	SetupSceneLighting();
}

/***********************************************************
 * RenderScene()
 *
 * Construct a desk lamp using multiple basic 3D shapes.
 * Transformations scale, rotate, and translate each part.
 ***********************************************************/
void SceneManager::LoadSceneTextures()
{
    // All assets are local; a missing texture leaves the original solid color.
    CreateGLTexture("textures/wood.png", "wood");
    CreateGLTexture("textures/dark.png", "dark");
    CreateGLTexture("textures/brass.png", "brass");
    CreateGLTexture("textures/steel.png", "steel");
    CreateGLTexture("textures/fabric.png", "fabric");
    CreateGLTexture("textures/rubber.png", "rubber");
    BindGLTextures();
}

void SceneManager::RenderTabletop()
{
    const glm::vec3 tabletopSize(11.0f, 1.0f, 9.0f);
    SetTransformations(tabletopSize, 0.0f, 0.0f, 0.0f, glm::vec3(0.0f));
    SetShaderColor(0.78f, 0.73f, 0.66f, 1.0f);
    SetShaderMaterial("wood");
    SetShaderTexture("wood");
    SetTextureUVScale(4.0f, 3.0f);
    m_basicMeshes->DrawPlaneMesh();
}

void SceneManager::RenderScene()
{
    // Both the tabletop and lamp use the textured Phong shader.
    m_pShaderManager->setIntValue(g_UseLightingName, true);
    RenderTabletop();
    DeskLamp::Render(*this);
    DesktopObjects::RenderBooks(*this);
    DesktopObjects::RenderMug(*this);
    DesktopObjects::RenderPlant(*this);
}

// Material-specific highlights distinguish wood, fabric and metal.
void SceneManager::DefineMaterials()
{
    m_objectMaterials = {
        {glm::vec3(0.90f), glm::vec3(0.16f), 24.0f, "wood"},
        {glm::vec3(0.95f), glm::vec3(0.30f), 40.0f, "dark"},
        {glm::vec3(0.95f), glm::vec3(0.65f, 0.48f, 0.25f), 64.0f, "brass"},
        {glm::vec3(0.95f), glm::vec3(0.65f), 80.0f, "steel"},
        {glm::vec3(1.0f), glm::vec3(0.06f), 8.0f, "fabric"},
        {glm::vec3(0.85f), glm::vec3(0.08f), 12.0f, "rubber"},
        {glm::vec3(0.9f), glm::vec3(0.08f), 12.0f, "paper"},
        {glm::vec3(0.95f), glm::vec3(0.45f), 48.0f, "ceramic"},
        {glm::vec3(0.9f), glm::vec3(0.12f), 18.0f, "leaf"}
    };
}

// A warm downward spotlight suggests the lamp's illumination; a cool
// directional fill and ambient term retain detail on every visible side.
void SceneManager::SetupSceneLighting()
{
    const glm::vec3 lampPosition(-3.0f, 3.12f, -1.5f);
    const glm::vec3 warmColor(1.0f, 0.80f, 0.56f);
    const glm::vec3 fillColor(0.65f, 0.76f, 1.0f);
    auto* shader = m_pShaderManager;
    shader->setIntValue("spotLight.bActive", true);
    shader->setVec3Value("spotLight.position", lampPosition);
    shader->setVec3Value("spotLight.direction", glm::normalize(glm::vec3(0.65f, -1.0f, 0.65f)));
    shader->setFloatValue("spotLight.cutOff", glm::cos(glm::radians(35.0f)));
    shader->setFloatValue("spotLight.outerCutOff", glm::cos(glm::radians(60.0f)));
    shader->setFloatValue("spotLight.constant", 1.0f);
    shader->setFloatValue("spotLight.linear", 0.09f);
    shader->setFloatValue("spotLight.quadratic", 0.032f);
    shader->setVec3Value("spotLight.ambient", glm::vec3(0.0f));
    shader->setVec3Value("spotLight.diffuse", warmColor * 1.65f);
    shader->setVec3Value("spotLight.specular", warmColor * 0.75f);
    shader->setIntValue("directionalLight.bActive", true);
    shader->setVec3Value("directionalLight.direction", glm::vec3(-0.5f, -1.0f, -0.7f));
    shader->setVec3Value("directionalLight.ambient", glm::vec3(0.30f));
    shader->setVec3Value("directionalLight.diffuse", fillColor * 0.55f);
    shader->setVec3Value("directionalLight.specular", fillColor * 0.40f);
    shader->setIntValue("pointLights[0].bActive", true);
    shader->setVec3Value("pointLights[0].position", glm::vec3(-1.0f, 4.0f, 2.0f));
    shader->setVec3Value("pointLights[0].ambient", glm::vec3(0.06f));
    shader->setVec3Value("pointLights[0].diffuse", warmColor * 0.60f);
    shader->setVec3Value("pointLights[0].specular", warmColor * 0.35f);
    std::cout << "Lighting: warm spotlight, point light and directional fill enabled." << std::endl;
}
