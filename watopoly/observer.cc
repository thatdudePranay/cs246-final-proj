export module Observer;

export class Observer {
  public:
    virtual void notify() = 0;
    virtual ~Observer() = default;
};
