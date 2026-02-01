#include<string>

class game{
private:
    sf::RectangleShape table;
    sf::RectangleShape net;
    sf::RectangleShape p1;
    sf::RectangleShape p2;
    sf::CircleShape ball;

    float ball_rad;
    float ball_vx;
    float ball_vy;
    float vy_factor;

    int score_p1;
    int score_p2;

    float offset_x;
    float offset_y;
    float table_offset;

    float min_x;
    float min_y;
    float max_y;
    float max_x;

    float player_height;
    float player_width;
    float player_speed;

    sf::Font font;
    sf::Text score1;
    sf::Text score2;
public:
    game(sf::RenderWindow&);
    void draw(sf::RenderWindow&);
    void move_p1_up();
    void move_p1_down();
    void move_p2_up();
    void move_p2_down();
    void begin(int pid);
    bool move_ball();
    bool reset();
    std::string tostr(int num);
};

game::game(sf::RenderWindow& window)
{
    sf::Vector2u window_size = window.getSize();
    offset_y = window_size.y/20.f;
    offset_x = window_size.x/20.f;
    min_x = offset_x;
    min_y = offset_y;
    max_x = window_size.x - offset_x;
    max_y = window_size.y - offset_y;
    table.setSize({max_x-min_x,max_y-min_y});
    table.setPosition({min_x,min_y});
    table.setFillColor(sf::Color::Black);
    table.setOutlineColor(sf::Color(109,156,110));
    table.setOutlineThickness(2.f);

    net.setSize({2,max_y-min_y});
    net.setPosition({(max_x+min_x)/2.f,offset_y});
    net.setFillColor(sf::Color::Black);
    net.setOutlineColor(sf::Color(109,156,110));
    net.setOutlineThickness(1.f);

    score_p1=0;
    score_p2=0;

    font.loadFromFile("arialceb.ttf");
    score1.setFont(font);
    score1.setCharacterSize(offset_x/2);
    score1.setFillColor(sf::Color(109,156,110));
    score1.setPosition({offset_x/4,offset_y});
    score1.setString(tostr(score_p1));
    score2.setFont(font);
    score2.setCharacterSize(offset_x/2);
    score2.setFillColor(sf::Color(109,156,110));
    score2.setPosition({max_x + offset_x/4,offset_y});
    score2.setString(tostr(score_p2));

    table_offset = 5.f;
    player_width = 5.f;
    player_height = 40.f;
    player_speed = 1.f;

    p1.setSize({player_width,player_height});
    p1.setFillColor(sf::Color(109,156,110));
    p1.setOrigin({player_width,player_height/2.f});
    p1.setPosition({min_x + player_width + table_offset,(max_y+min_y)/2});
    p2.setSize({player_width,player_height});
    p2.setFillColor(sf::Color(109,156,110));
    p2.setOrigin({0,player_height/2});
    p2.setPosition({max_x - player_width - table_offset,(max_y+min_y)/2 });

    ball_rad = 10.f;
    ball_vx = 1.f;
    ball_vy = 1.f;
    vy_factor = 1.f;
    ball.setRadius(ball_rad);
    ball.setFillColor(sf::Color(109,156,110));
    ball.setPosition({0.f,0.f});
    ball.setOrigin({ball_rad/2.f,ball_rad/2.f});
    ball.setPosition({(max_x+min_x)/2.f,(max_y+min_y)/2.f});
}

std::string game::tostr(int num)
{
    if(num==0)
        return "0";

    std::string s;
    while(num>0)
    {
        int rem = num%10;
        num=num/10;
        s = char('0'+rem) + s;
    }
    return s;
}

void game::draw(sf::RenderWindow& window)
{
    window.draw(table);
    window.draw(net);
    window.draw(score1);
    window.draw(score2);
    window.draw(p1);
    window.draw(p2);
    window.draw(ball);
}

void game::move_p1_up()
{
    sf::Vector2f pos = p1.getPosition();

    if(pos.y - player_height/2 - player_speed >= min_y+table_offset)
        pos.y-=player_speed;

    p1.setPosition(pos);
}

void game::move_p2_up()
{
    sf::Vector2f pos = p2.getPosition();

    if(pos.y - player_height/2 - player_speed >= min_y+table_offset)
        pos.y-=player_speed;

    p2.setPosition(pos);
}

void game::move_p1_down()
{
    sf::Vector2f pos = p1.getPosition();

    if(pos.y + player_height/2 + player_speed <= max_y-table_offset)
        pos.y+=player_speed;

    p1.setPosition(pos);
}

void game::move_p2_down()
{
    sf::Vector2f pos = p2.getPosition();

    if(pos.y + player_height/2 + player_speed <= max_y-table_offset)
        pos.y+=player_speed;

    p2.setPosition(pos);
}

void game::begin(int pid)
{
    if(pid==1)
    {
        ball_vx = -ball_vx;
    }
}

bool game::move_ball()
{
    sf::Vector2f pos= ball.getPosition();
    bool reset=false;
    
    if(ball_vx<0)
    {
        if(pos.x + ball_vx - ball_rad >= min_x)
            pos.x+=ball_vx;
        else
        {
            score_p2++;
            reset=true;
        }

        sf::Vector2f playerpos = p1.getPosition();
        if(pos.x - ball_rad == playerpos.x && pos.y>=(playerpos.y-player_height/2) && pos.y<=(playerpos.y+player_height/2))
            ball_vx=-ball_vx;
    }
    else
    {
        if(pos.x + ball_vx + ball_rad <= max_x)
            pos.x+=ball_vx;
        else
        {
            score_p1++;
            reset=true;
        }

        sf::Vector2f playerpos = p2.getPosition();
        if(pos.x + ball_rad == playerpos.x && pos.y>=(playerpos.y-player_height/2) && pos.y<=(playerpos.y+player_height/2))
            ball_vx=-ball_vx;
    }

    if(ball_vy<0)
    {
        if(pos.y + ball_vy - ball_rad >= min_y-table_offset)
            pos.y+=ball_vy;
        else
            ball_vy=-ball_vy;
    }
    else
    {
        if(pos.y + ball_vy + ball_rad <= max_y-table_offset)
            pos.y+=ball_vy; 
        else
            ball_vy=-ball_vy;
    }

    ball.setPosition(pos);
    return reset;
}

bool game::reset()
{
    ball.setPosition({(max_x+min_x)/2.f,(max_y+min_y)/2.f});
    p1.setPosition({min_x + player_width + table_offset,(max_y+min_y)/2});
    p2.setPosition({max_x - player_width - table_offset,(max_y+min_y)/2 });
    score1.setString(tostr(score_p1));
    score2.setString(tostr(score_p2));
    ball_vx = 1.f;
    //vy_factor+=0.5f;          //uncomment for a little twist;
    //ball_vy = vy_factor;
    //player_speed++;

    return false;
}