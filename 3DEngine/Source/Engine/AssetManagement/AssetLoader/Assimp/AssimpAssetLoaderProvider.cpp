#include "AssimpAssetLoaderProvider.h"

#include <iostream>

#include <stb_image.h>

const std::string defaultTexturePath = "Ressources/Assets/DefaultTextures/";

MeshModelLoadedData AssimpAssetLoaderProvider::LoadMesh(const std::string path) const
{
    MeshModelLoadedData loadedModel;
    loadedModel.path = path;

    Assimp::Importer importer;

    const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_CalcTangentSpace);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) // if is Not Zero
    {
        std::cout << "ERROR::ASSIMP:: " << importer.GetErrorString() << std::endl;
        return loadedModel;
    }

    std::string directory = path.substr(0, path.find_last_of('/'));

    for (unsigned int i = 0; i < scene->mNumMaterials; i++)
    {
        loadedModel.materials.push_back(ProcessMaterial(*scene->mMaterials[i], directory));
    }

    // process ASSIMP's root node recursively
    ProcessNode(loadedModel, *scene->mRootNode, *scene);

    return loadedModel;
}

TextureLoadedData AssimpAssetLoaderProvider::LoadTexture(const std::string path) const
{
    TextureLoadedData loadedTexture;
    loadedTexture.path = path;

    int width, height, nrComponents;
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrComponents, 0);

    size_t size = width * height * nrComponents;

    if (data)
    {
        loadedTexture.data = std::vector<unsigned char>(data, data + size);
    }
    else
    {
        loadedTexture.data = std::vector<unsigned char>();
    }
    loadedTexture.width = width;
    loadedTexture.height = height;
    loadedTexture.nrComponents = nrComponents;

    stbi_image_free(data);

    return loadedTexture;
}

void AssimpAssetLoaderProvider::ProcessNode(MeshModelLoadedData& model, const aiNode& node, const aiScene& scene) const
{
    // process each mesh located at the current node
    for (unsigned int i = 0; i < node.mNumMeshes; i++)
    {
        // the node object only contains indices to index the actual objects in the scene. 
        // the scene contains all the data, node is just to keep stuff organized (like relations between nodes).
        aiMesh* mesh = scene.mMeshes[node.mMeshes[i]];
        model.meshes.push_back(ProcessMesh(model, *mesh, scene));
    }
    // after we've processed all of the meshes (if any) we then recursively process each of the children nodes
    for (unsigned int i = 0; i < node.mNumChildren; i++)
    {
        ProcessNode(model, *node.mChildren[i], scene);
    }
}

MeshLoadedData AssimpAssetLoaderProvider::ProcessMesh(MeshModelLoadedData& model, const aiMesh& mesh, const aiScene& scene) const
{   
    MeshLoadedData loadedMesh;

    std::vector<VertexData> vertices;
    std::vector<unsigned int> indices;

    for (unsigned int i = 0; i < mesh.mNumVertices; i++)
    {
        VertexData vertex;
        glm::vec3 vector; // we declare a placeholder vector since assimp uses its own vector class that doesn't directly convert to glm's vec3 class so we transfer the data to this placeholder glm::vec3 first.
        // positions
        vector.x = mesh.mVertices[i].x;
        vector.y = mesh.mVertices[i].y;
        vector.z = mesh.mVertices[i].z;
        vertex.position = vector;

        // normals
        if (mesh.HasNormals())
        {
            vector.x = mesh.mNormals[i].x;
            vector.y = mesh.mNormals[i].y;
            vector.z = mesh.mNormals[i].z;
            vertex.normal = vector;
        }

        // texture coordinates
        if (mesh.mTextureCoords[0]) // does the mesh contain texture coordinates?
        {
            vector.x = mesh.mTextureCoords[0][i].x;
            vector.y = mesh.mTextureCoords[0][i].y;
            vertex.uv = glm::vec2{ vector.x, vector.y };
        }
        else
        {
            vertex.uv = glm::vec2(0.0f, 0.0f);
        }

        vertex.tangent.x = mesh.mTangents[i].x;
        vertex.tangent.y = mesh.mTangents[i].y;
        vertex.tangent.z = mesh.mTangents[i].z;

        vertex.bitangent.x = mesh.mBitangents[i].x;
        vertex.bitangent.y = mesh.mBitangents[i].y;
        vertex.bitangent.z = mesh.mBitangents[i].z;

        vertices.push_back(vertex);
    }

    for (unsigned int i = 0; i < mesh.mNumFaces; i++)
    {
        aiFace face = mesh.mFaces[i];
		for (unsigned int j = 0; j < face.mNumIndices; j++)
		{
			indices.push_back(face.mIndices[j]);
		}
    }

    loadedMesh.vertices = vertices;
    loadedMesh.indices = indices;
    loadedMesh.materialId = mesh.mMaterialIndex;

    return loadedMesh;
}

MaterialLoadedData AssimpAssetLoaderProvider::ProcessMaterial(const aiMaterial& material, std::string directoryPath) const
{
    MaterialLoadedData materialLoaded;

    materialLoaded.id = material.GetName().C_Str();

    ProcessMaterialTextures(materialLoaded, material, aiTextureType_DIFFUSE, directoryPath);
    ProcessMaterialTextures(materialLoaded, material, aiTextureType_SPECULAR, directoryPath);
    ProcessMaterialTextures(materialLoaded, material, aiTextureType_HEIGHT, directoryPath);

    material.Get(AI_MATKEY_SHININESS, materialLoaded.shininess);

    return materialLoaded;
}

void AssimpAssetLoaderProvider::ProcessMaterialTextures(MaterialLoadedData& loadedMaterial, const aiMaterial& material, const aiTextureType& textureType, std::string directoryPath) const
{
    if (material.GetTextureCount(textureType) > 0)
    {
        aiString str;
        material.GetTexture(textureType, 0, &str);

        switch (textureType)
        {
        case aiTextureType_DIFFUSE:
            loadedMaterial.albedoTexturePath = directoryPath + '/' + str.C_Str();
            break;
        case aiTextureType_SPECULAR:
            loadedMaterial.specularMapPath = directoryPath + '/' + str.C_Str();
            break;
        case aiTextureType_HEIGHT:
            loadedMaterial.normalMapPath = directoryPath + '/' + str.C_Str();
            break;
        default:
            break;
        }
    }
    else //CODE REVIEW : Voir pour faire ça plus proprement
    {
        switch (textureType)
        {
        case aiTextureType_DIFFUSE:
            loadedMaterial.albedoTexturePath = defaultTexturePath + "default_white.jpg";
            break;
        case aiTextureType_SPECULAR:
            loadedMaterial.specularMapPath = defaultTexturePath + "default_black.jpg";
            break;
        case aiTextureType_HEIGHT:
            loadedMaterial.normalMapPath = defaultTexturePath + "default_normal.jpg";
            break;
        default:
            break;
        }
    }
}
