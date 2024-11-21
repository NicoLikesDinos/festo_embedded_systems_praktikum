class Item {
    public:
        Item();
        virtual ~Item();
        
        int32_t PieceID;
        int8_t PieceType;
        void evalState();
};