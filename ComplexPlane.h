#ifndef COMPLEX_PLANE_H
#define COMPLEX_PLANE_H

#include <SFML/Graphics.hpp>
#include <cstddef>

const unsigned int MAX_ITER = 64;
const float BASE_WIDTH = 4.0f;
const float BASE_HEIGHT = 4.0f;

class ComplexPlane : public sf::Drawable
{
public:
    ComplexPlane(int pixelWidth, int pixelHeight);
    void updateRender();

private:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    std::size_t countIterations(sf::Vector2f coord);
    sf::Vector2f mapPixelToCoords(sf::Vector2i pixel);

    sf::Vector2u m_pixelSize;
    float m_aspectRatio;
    sf::Vector2f m_planeCenter;
    sf::Vector2f m_planeSize;
    sf::VertexArray m_vArray;
};

#endif
