export module Display;

import Observer;
import Game;

export class Display : public Observer {
    // Allows DIsplay to access Game without directly copying or modifying
    const Game &game;
  public:
    Display(const Game &game);
    // overrides the inherited virtual
    void notify() override;
    // just our drawing func
    void render() const;
};
