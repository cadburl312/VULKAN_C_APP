#include "Camera.h"
#include <iostream>
#include <numbers>
#include "UtilityFunctions.h"



void Camera::centerCameraAt(std::array<double, 3> positionVector)
{
}

void Camera::performCameraRotation(double xVec, double yVec)
{
}

std::array<double, 3> Camera::getPosition()
{
    return {x,y,z};
}

double Camera::getFocusX()
{
    return x_focus_point;
}

double Camera::getFocusY()
{
    return y_focus_point;
}

double Camera::getFocusZ()
{
    return z_focus_point;
}

std::array<double, 3> Camera::getAngleVector()
{
    return {angleX, angleY, angleZ};
}

void Camera::setCameraPosition(std::array<double, 3> cameraPos)
{
    x = cameraPos[0];
    y = cameraPos[1];
    z = cameraPos[2];
}

void Camera::setCameraFocusPoint(std::array<double, 3> cameraFocusPos)
{
    x_focus_point = cameraFocusPos[0];
    y_focus_point = cameraFocusPos[1];
    z_focus_point = cameraFocusPos[2];
    alpha = 0.0; //TODO MAKE THIS BETTER, TEMPORARY RESET OF ANGLE
    beta = 0.0;
}

void Camera::setCameraAngle(std::array<double, 3> cameraAngle)
{
    angleX = cameraAngle[0];
    angleY = cameraAngle[1];
    angleZ = cameraAngle[2];
}

void Camera::performCameraRotation(double frameTime, double resolutionScaler, double changeX, double changeY) // investigate floating point errors
{ // currently just maps 5 pixels to 1 degree rotation.
    double pi = 3.14159265358979; // sort to be real constant
    //std::cout << "change in x " << changeX << "\n";
    //std::cout << "change in y " << changeY << "\n";
    double degreeToRadian = 0.0174533;
    alpha += degreeToRadian * ((-1 * (changeX / 5)) * frameTime);
    beta += degreeToRadian * (( - 1 * (changeY / 5)) * frameTime);


    alpha = fmod(alpha, 2 * pi);
    beta = fmod(beta, 2 * pi);

    // keep them positive
    if (alpha < 0) alpha += 2 * pi;
    if (beta < 0) beta += 2 * pi;

    glm::dvec3 toCenterVector = glm::dvec3(this->x - this->x_focus_point, this->y - this->y_focus_point, this->z - this->z_focus_point); //convert camera to vec3, maybe move to 64 bit for accuracy
    double radius = glm::length(toCenterVector);

    //alpha = (1 / 2 * pi);

    z = z_focus_point + ( - 1 * (radius * ((std::cos(alpha)) * cos(beta))));
    y = y_focus_point + (radius * sin(beta));
    x = x_focus_point + (radius * (sin(alpha) * cos(beta)));

} //REfactor rotational code

void Camera::printCameraPosition()
{
    std::cout << "Camera Position:\n";
    std::cout << "  x: " << x << "\n";
    std::cout << "  y: " << y << "\n";
    std::cout << "  z: " << z << "\n";

    
        std::cout << "Camera Position focus :\n";
        std::cout << "  x: " << x_focus_point << "\n";
        std::cout << "  y: " << y_focus_point << "\n";
        std::cout << "  z: " << z_focus_point << "\n";

    ////std::cout << "Camera Angles:\n";
    ////std::cout << "  angleX: " << angleX << "\n";
    ////std::cout << "  angleY: " << angleY << "\n";
    ////std::cout << "  angleZ: " << angleZ << "\n";
    std::cout << "alpha: " << alpha << "\n";
    std::cout << "beta: " << beta << "\n";
}

void Camera::performZoom(double scalingFactor)
{
    glm::dvec3 toCenterVector = glm::dvec3(this->x_focus_point,this->y_focus_point,this->z_focus_point);
    glm::dvec3 positionVector = glm::dvec3(this->x, this->y, this->z);
    glm::dvec3 toCenter = toCenterVector - positionVector;
    double len = glm::length(toCenter);
    glm::dvec3 scaledToCenter = toCenter / len;

    double magnitude = glm::length(scaledToCenter);
    glm::dvec3 result = positionVector + (scaledToCenter * (magnitude) * scalingFactor);
    this->x = result.x;
    this->y = result.y;
    this->z = result.z;

    this->printCameraPosition();
}

void printMat4(const glm::mat4& m) {
    for (int row = 0; row < 4; row++) {
        std::cout << m[0][row] << " "
            << m[1][row] << " "
            << m[2][row] << " "
            << m[3][row] << "\n";
    }
}

void Camera::performMouseClickRayCast(UniformBufferObject &ubo, std::vector<VirtualSpaceObject> &virtualSpaceObjects, int x, int y)
{
    //TODO get width and height not hard coded

    int  WIDTH = 800;
    int  HEIGHT = 600;


    double xMapped = -1 + 2 * ((double)x / (double)800);
    double yMapped = -1 + 2 * ((double)y / (double)600);

    //std::cout << "x: " << x << " x mapped : " << xMapped << "\n";
    //std::cout << "y: " << y << " y mapped : " << yMapped << "\n";


    glm::vec4 pixelSpaceCoordinate = glm::vec4(xMapped, yMapped, 0, 1);
    glm::vec4 homogenousRayVector = glm::inverse(ubo.proj) * pixelSpaceCoordinate;
    glm::vec3 rayVector = glm::vec3(homogenousRayVector) / homogenousRayVector.w;
    int i = 0;

    //std::cout << "Ray: ("
    //    << rayVector.x << ", "
    //    << rayVector.y << ", "
    //    << rayVector.z << ")\n";
    

    for (auto& obj : virtualSpaceObjects) {

        glm::vec4 debug =  ubo.proj * ubo.view* ubo.models[i] * glm::vec4(0, 0, 0, 1);



        float radius;
        //std::cout << "virtual: ("
        //    << obj.getX() << ", "
        //    << obj.getY() << ", "
        //    << obj.getZ() << ")\n";

        glm::vec4 homogenousSphereCenter = ubo.view * ubo.models[i] * glm::vec4(0, 0, 0, 1);



        glm::vec3 center = glm::vec3(homogenousSphereCenter) / homogenousSphereCenter.w;

        //std::cout << "sphere: ("
        //    << center.x << ", "
        //    << center.y << ", "
        //    << center.z << ")\n";


        if (Utilityfunctions::raySphereIntersect(glm::vec3(0, 0, 0), glm::normalize(rayVector), center, ubo.models[i][0][0], radius)) {
            std::cout << "i acheived an intersection for object: " << i;
        }
        i++;


    }

}




