class CCounter {
    int m_Val;
    int m_InitVal;
  public:
    CCounter ( int initVal ) { m_InitVal = initVal; Reset (); }
    void Increment ( ) { m_Val++; }
    void Decrement ( ) { m_Val--; }
    void Reset ( ) { m_Val = m_InitVal; }
    int Value ( ) { return m_Val; }
};