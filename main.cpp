#include<SFML/Graphics.hpp>
#include"game.hpp"

int main()
{
    sf::Vector2u res({800,500});
    sf::RenderWindow window({res.x,res.y},"pong");

    game pong(window);

    window.setVerticalSyncEnabled(true);

    bool p1_up=false;
    bool p2_up=false;
    bool p1_down=false;
    bool p2_down=false;

    bool game=false;
    bool reset=false;

    while(window.isOpen())
    {
        sf::Event event;
        while(window.pollEvent(event))
        {
            switch(event.type)
            {
                case sf::Event::Closed:
                    window.close();
                    break;

                case sf::Event::KeyPressed:
                {
                    if(event.key.scancode == sf::Keyboard::Scan::W)
                    {
                        p1_up = true;
                        if(!game)
                        {
                            game=true;
                            pong.begin(1);
                        }
                    }
                    if(event.key.scancode == sf::Keyboard::Scan::S)
                    {
                        p1_down = true;
                        if(!game)
                        {
                            game=true;
                            pong.begin(1);
                        }
                    }
                    if(event.key.scancode == sf::Keyboard::Scan::Up)
                    {
                        p2_up = true;
                        if(!game)
                        {
                            game=true;
                            pong.begin(2);
                        }
                    }
                    if(event.key.scancode == sf::Keyboard::Scan::Down)
                    {
                        p2_down = true;
                        if(!game)
                        {
                            game=true;
                            pong.begin(2);
                        }
                    }
                    break;
                }

                case sf::Event::KeyReleased:
                {
                    if(event.key.scancode == sf::Keyboard::Scan::W)
                        p1_up = false;
                    if(event.key.scancode == sf::Keyboard::Scan::S)
                        p1_down = false;
                    if(event.key.scancode == sf::Keyboard::Scan::Up)
                        p2_up = false;
                    if(event.key.scancode == sf::Keyboard::Scan::Down)
                        p2_down = false;
                    break;
                }

                default: break;
            }
        }

        if(p1_up)
            pong.move_p1_up();
        if(p2_up)
            pong.move_p2_up();
        if(p1_down)
            pong.move_p1_down();
        if(p2_down)
            pong.move_p2_down();
        if(game)
            reset = pong.move_ball();
        
        if(reset)
        {
            reset = pong.reset();
            game=false;
        }


        window.clear(sf::Color(37,43,37));
        pong.draw(window);
        window.display();
    }
}