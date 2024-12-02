class Item {
    public:
        Item();
        virtual ~Item();
        
        int32_t m_pieceID;
        int8_t m_pieceType;
        void evalState();
};
